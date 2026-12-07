import { randomBytes, timingSafeEqual } from "node:crypto";
import { createServer, type IncomingMessage, type ServerResponse } from "node:http";
import type { AddressInfo } from "node:net";
import type { Session } from "./client";

const host = "127.0.0.1";
const helloPath = "/leetcode/hello";
const sessionPath = "/leetcode/session";
const nonceHeader = "x-leetcode-nonce";
const maximumBodyBytes = 16_384;

function validCookie(value: unknown): value is string {
  return typeof value === "string" && /^[\x21-\x7e]+$/.test(value) && !/[";,\\]/.test(value);
}

function readSession(request: IncomingMessage, response: ServerResponse, accept: (session: Session) => void): void {
  const chunks: Buffer[] = [];
  let size = 0;

  request.on("data", (chunk: Buffer) => {
    if (response.writableEnded) return;
    size += chunk.length;
    if (size > maximumBodyBytes) {
      response.writeHead(413, { Connection: "close" }).end();
    } else {
      chunks.push(chunk);
    }
  });
  request.on("error", () => {
    if (!response.writableEnded) response.writeHead(400).end();
  });
  request.on("end", () => {
    if (response.writableEnded) return;
    let payload: { session?: unknown; csrf?: unknown } | null;
    try {
      payload = JSON.parse(Buffer.concat(chunks).toString("utf8"));
    } catch {
      response.writeHead(400).end();
      return;
    }
    if (!payload || !validCookie(payload.session) || !validCookie(payload.csrf)) {
      response.writeHead(400).end();
      return;
    }
    accept({ session: payload.session, csrf: payload.csrf });
  });
}

export class BrowserAuthorization {
  private active?: AbortController;

  constructor(
    private readonly helperOrigin: string,
    private readonly openInChrome: (url: string) => Promise<void>,
    private readonly helperMissing?: () => void,
  ) {
    if (!/^chrome-extension:\/\/[a-p]{32}$/.test(helperOrigin)) {
      throw new Error("Invalid origin configured for the LeetCode Chrome helper.");
    }
  }

  async request(signal: AbortSignal): Promise<Session | undefined> {
    if (this.active) throw new Error("A LeetCode browser sign-in is already open.");
    if (signal.aborted) return;

    const controller = new AbortController();
    this.active = controller;
    const canceled = AbortSignal.any([signal, controller.signal]);
    const nonce = randomBytes(32).toString("hex");

    try {
      return await new Promise<Session | undefined>((resolve, reject) => {
        let port: number | undefined;
        let done = false;
        let helperSeen = false;
        let accepted: Session | undefined;
        let timeout: NodeJS.Timeout | undefined;
        let helperTimer: NodeJS.Timeout | undefined;

        const server = createServer((request, response) => {
          response.setHeader("Cache-Control", "no-store");
          if (port === undefined || request.headers.host !== `${host}:${port}`) {
            response.writeHead(403).end();
            return;
          }

          const isHello = request.url === helloPath;
          const isSession = request.url === sessionPath;
          if (!isHello && !isSession) {
            response.writeHead(404).end();
            return;
          }

          const origin = request.headers.origin;
          const isHelperOrigin = origin === this.helperOrigin;
          if (!isHelperOrigin && !(isHello && request.method === "GET" && origin === undefined)) {
            response.writeHead(403).end();
            return;
          }
          if (isHelperOrigin) response.setHeader("Access-Control-Allow-Origin", this.helperOrigin);

          if (request.method === "OPTIONS") {
            const method = isHello ? "GET" : "POST";
            if (request.headers["access-control-request-method"] !== method) {
              response.writeHead(405).end();
              return;
            }
            response.setHeader("Access-Control-Allow-Methods", method);
            response.setHeader("Access-Control-Allow-Headers", "Content-Type, X-LeetCode-Nonce");
            if (request.headers["access-control-request-private-network"] === "true") {
              response.setHeader("Access-Control-Allow-Private-Network", "true");
            }
            response.writeHead(204).end();
            return;
          }

          const suppliedNonce = request.headers[nonceHeader];
          if (typeof suppliedNonce !== "string" || !/^[0-9a-f]{64}$/.test(suppliedNonce) ||
              !timingSafeEqual(Buffer.from(suppliedNonce), Buffer.from(nonce))) {
            response.writeHead(403).end();
            return;
          }
          if (isHello && request.method === "GET") {
            helperSeen = true;
            response.writeHead(204).end();
            return;
          }
          if (!isSession || request.method !== "POST") {
            response.writeHead(405).end();
            return;
          }
          if (!/^application\/json\s*(?:;|$)/i.test(request.headers["content-type"] ?? "")) {
            response.writeHead(415).end();
            return;
          }
          if (Number(request.headers["content-length"]) > maximumBodyBytes) {
            response.writeHead(413, { Connection: "close" }).end();
            return;
          }

          helperSeen = true;
          readSession(request, response, session => {
            if (done || accepted) {
              response.writeHead(409).end();
              return;
            }
            accepted = session;
            response.once("finish", () => finish(accepted));
            response.once("close", () => finish(accepted));
            response.writeHead(204, { Connection: "close" }).end();
          });
        });
        server.setTimeout(10_000, socket => socket.destroy());
        server.maxHeadersCount = 25;

        const stop = () => finish();
        function finish(session?: Session, error?: Error): void {
          if (done) return;
          done = true;
          clearTimeout(timeout);
          clearTimeout(helperTimer);
          canceled.removeEventListener("abort", stop);
          server.close();
          server.closeAllConnections();
          if (error) reject(error);
          else resolve(session);
        }

        timeout = setTimeout(() => finish(undefined, new Error(
          "LeetCode browser sign-in timed out. Run LeetCode: Sign In to try again."
        )), 5 * 60_000);
        canceled.addEventListener("abort", stop, { once: true });
        if (canceled.aborted) {
          stop();
          return;
        }
        server.on("error", () => finish(undefined, new Error(
          "VS Code could not start the local LeetCode sign-in connection."
        )));
        server.listen(0, host, () => {
          if (done) {
            server.close();
            return;
          }
          port = (server.address() as AddressInfo).port;
          helperTimer = setTimeout(() => {
            if (!helperSeen && !done) this.helperMissing?.();
          }, 5_000);
          const target = new URL(`${this.helperOrigin}/connect.html`);
          target.hash = new URLSearchParams({ port: String(port), nonce }).toString();
          void Promise.resolve().then(() => this.openInChrome(target.href)).catch(() =>
            finish(undefined, new Error("VS Code could not open the LeetCode Chrome helper."))
          );
        });
      });
    } finally {
      this.active = undefined;
    }
  }

  dispose(): void {
    this.active?.abort();
  }
}
