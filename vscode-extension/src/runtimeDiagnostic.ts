import { stripVTControlCharacters } from "node:util";

interface RuntimeDiagnostic {
  line: number;
  column?: number;
  message: string;
}

// Only solution.cpp uses LeetCode's submitted-source coordinates. The generated
// prog_joined.cpp and standard library files each have a different line layout.
const sourceFile = String.raw`(?:[^\s():]*[/\\])?solution\.cpp`;
const websiteLocation = new RegExp(String.raw`^\s*Line\s+(\d+)\s*:(?:\s*Char\s+(\d+)\s*:)?(?!\s*Char\b)\s*(\S.*?)\s+\(${sourceFile}\)\s*$`, "i");
const compilerLocation = new RegExp(String.raw`^\s*${sourceFile}:(\d+)(?::(\d+))?:\s*runtime error:\s*(.+)$`, "i");
const stackLocation = new RegExp(String.raw`^\s*#\d+\s+(?:0x[\da-f]+\s+)?in\s+(.+?)\s+${sourceFile}:(\d+)(?::(\d+))?(?=\s|$)`, "i");
const sanitizer = /\b((?:Address|UndefinedBehavior|Memory|Thread|Leak)Sanitizer:\s*.+)/i;
const harnessFunction = /(?:^|[\s:])(?:main|_start|_Deserializer_|_Serializer_|__\w+)(?:[.:]\w*|$)/;
const otherStack = /^\s*(?:(?:previously )?(?:allocated|freed|created) by\b|(?:Uninitialized value was|Thread \S+|Memory) created\b|SUMMARY:)/i;

function location(line: string, column: string | undefined, cause: string): RuntimeDiagnostic | undefined {
  const lineNumber = Number(line);
  if (!Number.isSafeInteger(lineNumber) || lineNumber < 1) return;
  const columnNumber = column === undefined ? undefined : Number(column);
  if (columnNumber !== undefined && (!Number.isSafeInteger(columnNumber) || columnNumber < 1)) return;
  const message = cause.trim();
  return { line: lineNumber, column: columnNumber, message: message.length > 260 ? `${message.slice(0, 257)}…` : message };
}

export function parseRuntimeDiagnostic(detail: string): RuntimeDiagnostic | undefined {
  const lines = stripVTControlCharacters(detail).split(/\r?\n/);
  let cause = "";
  let previousFrame: number | undefined;
  for (const line of lines) {
    if (otherStack.test(line)) break;

    const direct = websiteLocation.exec(line) ?? compilerLocation.exec(line);
    if (direct) {
      const found = location(direct[1], direct[2], direct[3].replace(/^runtime error:\s*/i, ""));
      if (found) return found;
    }

    const frameNumber = /^\s*#(\d+)\s/.exec(line);
    if (!frameNumber) {
      if (previousFrame !== undefined) break;
      const runtime = /\bruntime error:\s*(.+)/i.exec(line)?.[1];
      const summary = sanitizer.exec(line)?.[1];
      if (runtime) cause = runtime.replace(/\s+\([^()]+\.(?:h|hpp|cpp|cc)\)\s*$/i, "");
      else if (summary) cause = summary.replace(/\s+on (?:unknown )?address\b.*$/i, "");
      continue;
    }

    const index = Number(frameNumber[1]);
    if (previousFrame !== undefined && index <= previousFrame) break;
    previousFrame = index;
    const frame = stackLocation.exec(line);
    if (!frame || harnessFunction.test(frame[1].split("(", 1)[0].trimEnd())) continue;
    const found = location(frame[2], frame[3], cause);
    if (found) return found;
  }
  return undefined;
}
