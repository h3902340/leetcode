export type Token = {
  text: string;
  start: number;
  end: number;
  kind: "word" | "symbol" | "literal" | "directive" | "comment";
};

export function* lexCpp(source: string): Generator<Token> {
  const rawStart = /(?:u8|u|U|L)?R"([^ ()\\\t\v\f\r\n]{0,16})\(/y;
  const word = /[a-zA-Z_][a-zA-Z0-9_]*/y;
  const number = /(?:[0-9]|\.[0-9])(?:[eEpP][+-]|[0-9a-zA-Z_.]|'[0-9a-zA-Z_])*/y;
  for (let start = 0; start < source.length;) {
    if (/\s/.test(source[start])) {
      start++;
      continue;
    }

    let end = start + 1;
    let kind: Token["kind"] = "symbol";
    const first = source[start];
    const second = source[end];
    rawStart.lastIndex = start;
    word.lastIndex = start;
    number.lastIndex = start;
    const raw = rawStart.exec(source);
    if (raw) {
      const tail = `)${raw[1]}"`;
      const index = source.indexOf(tail, rawStart.lastIndex);
      end = index === -1 ? source.length : index + tail.length;
      kind = "literal";
    } else if (first === "/" && second === "*") {
      const index = source.indexOf("*/", start + 2);
      end = index === -1 ? source.length : index + 2;
      kind = "comment";
    } else if ((first === "/" && second === "/") ||
      (first === "#" && !source.slice(source.lastIndexOf("\n", start - 1) + 1, start).trim())) {
      kind = first === "#" ? "directive" : "comment";
      let lineEnd = source.indexOf("\n", start);
      while (lineEnd !== -1 && /\\\r?$/.test(source.slice(Math.max(start, lineEnd - 2), lineEnd))) {
        lineEnd = source.indexOf("\n", lineEnd + 1);
      }
      end = lineEnd === -1 ? source.length : lineEnd;
    } else if (first === '"' || first === "'") {
      kind = "literal";
      while (end < source.length) {
        const character = source[end++];
        if (character === first) {
          break;
        }
        if (character === "\\") {
          end = Math.min(source.length, end + 1);
        }
      }
    } else if (number.test(source)) {
      end = number.lastIndex;
      kind = "literal";
    } else if (word.test(source)) {
      end = word.lastIndex;
      kind = "word";
    } else if (first === ":" && second === ":") {
      end++;
    }
    yield { start, end, kind, text: source.slice(start, end) };
    start = end;
  }
}

function findMatch(tokens: Token[], start: number, open: string, close: string): number {
  let depth = 0;
  for (let index = start; index < tokens.length; index++) {
    if (tokens[index].text === open) {
      depth++;
    } else if (tokens[index].text === close && --depth === 0) {
      return index;
    }
  }
  return -1;
}

export function mainRange(tokens: Token[], main: number): { left: number; right: number } | undefined {
  if (tokens[main + 1]?.text !== "(") {
    return undefined;
  }
  let left = main - 1;
  const returnType = tokens[left]?.text;
  if (returnType !== "int" && returnType !== "signed" && returnType !== "auto" && returnType !== "int32_t") {
    return undefined;
  }
  if (returnType === "int32_t" && tokens[left - 1]?.text === "::" && tokens[left - 2]?.text === "std") {
    left -= 2;
  }
  if (returnType === "int" && tokens[left - 1]?.text === "signed") {
    left--;
  }
  const parametersEnd = findMatch(tokens, main + 1, "(", ")");
  if (parametersEnd < 0) {
    return undefined;
  }
  let body = parametersEnd + 1;
  // Allow noexcept, attributes and trailing return type, but stop at a declaration or call.
  while (body < tokens.length && !["{", ";", "}", "="].includes(tokens[body].text)) {
    body++;
  }
  if (tokens[body]?.text !== "{") {
    return undefined;
  }
  const right = findMatch(tokens, body, "{", "}");
  if (right < 0) {
    throw new Error("Could not find the end of the local main(). Check its braces or mark the submission region.");
  }
  // A standard attribute sequence before the return type belongs to main.
  while (tokens[left - 1]?.text === "]" && tokens[left - 2]?.text === "]") {
    let start = left - 3;
    while (start > 0 && !(tokens[start - 1].text === "[" && tokens[start].text === "[")) {
      start--;
    }
    if (start === 0) {
      break;
    }
    left = start - 1;
  }
  return { left, right };
}

const localUtility = /^(?:jread_\w+|jprint(?:_\w+)?|jtimer|anyOrderEqual|coorEqual|listEqual|graphEqual|binaryTreeEqual|vectorDoubleEqual)$/;

interface KeptSpan {
  start: number;
  end: number;
  originalStart: number;
}

function extractSubmission(source: string, kept?: KeptSpan[]): { code: string; trimStart: number } {
  const original = Array.from(lexCpp(source));
  const markers = original.filter(token =>
    token.kind === "comment" && /^\/\/\s*leetcode:(begin|end)\s*$/.test(token.text) &&
    !source.slice(source.lastIndexOf("\n", token.start - 1) + 1, token.start).trim());
  let originalStart = 0;
  if (markers.length) {
    if (markers.length !== 2 || !markers[0].text.includes(":begin") || !markers[1].text.includes(":end")) {
      throw new Error("Use one // leetcode:begin and one // leetcode:end marker, in that order.");
    }
    originalStart = markers[0].end;
    source = source.slice(originalStart, markers[1].start);
  }

  const tokens = (markers.length ? Array.from(lexCpp(source)) : original)
    .filter(token => token.kind !== "comment");
  const removed: Array<{ start: number; end: number }> = [];
  let importedJutil = false;
  let braces = 0;
  for (let index = 0; index < tokens.length; index++) {
    const token = tokens[index];
    if (braces === 0 && token.text === "main") {
      const range = mainRange(tokens, index);
      if (range) {
        removed.push({ start: tokens[range.left].start, end: tokens[range.right].end });
        index = range.right;
        continue;
      }
    }
    if (token.kind === "directive") {
      const include = /^#\s*include\s*(?:"([^"\n]+)"|<([^>\n]+)>)/.exec(token.text);
      if (include && /^(?:\.\/)?Jutil\.h$/.test(include[1] ?? include[2])) {
        removed.push(token);
        importedJutil = true;
      } else if (include?.[1]) {
        throw new Error(`LeetCode cannot read local header "${include[1]}". Inline the required code before submitting.`);
      }
    }
    if (token.text === "{") {
      braces++;
    } else if (token.text === "}") {
      braces--;
    }
  }

  let result = "";
  function keep(start: number, end: number): void {
    if (start === end) return;
    kept?.push({ start: result.length, end: result.length + end - start, originalStart: originalStart + start });
    result += source.slice(start, end);
  }
  let offset = 0;
  for (const { start, end } of removed) {
    keep(offset, start);
    offset = end;
  }
  keep(offset, source.length);
  const code = result.trim();
  if (!code) {
    throw new Error("There is no C++ solution to send.");
  }
  if (importedJutil) {
    const usage = Array.from(lexCpp(code)).find(token =>
      token.kind === "word" && localUtility.test(token.text));
    if (usage) {
      throw new Error(`${usage.text} depends on the local Jutil library. Inline or replace that helper before submitting.`);
    }
  }
  return { code, trimStart: kept ? result.indexOf(code) : 0 };
}

export function submissionSource(source: string): string {
  return extractSubmission(source).code;
}

export interface MappedSubmissionSource {
  code: string;
  /** Convert a zero-based submitted line and UTF-16 character to the original editor offset. */
  sourceOffset(line: number, character?: number): number | undefined;
}

export function mappedSubmissionSource(source: string): MappedSubmissionSource {
  const kept: KeptSpan[] = [];
  const { code, trimStart } = extractSubmission(source, kept);
  const lines: { start: number; end: number }[] = [];
  let start = 0;
  for (const newline of code.matchAll(/\r\n|\n|\r/g)) {
    lines.push({ start, end: newline.index });
    start = newline.index + newline[0].length;
  }
  lines.push({ start, end: code.length });

  return {
    code,
    sourceOffset(line, character = 0) {
      const range = lines[line];
      if (!range || !Number.isSafeInteger(character) || character < 0 || range.start + character > range.end) return;
      const offset = trimStart + range.start + character;
      if (offset >= trimStart + code.length) return;
      const span = kept.find(({ start, end }) => offset >= start && offset < end);
      if (span) return span.originalStart + offset - span.start;
    }
  };
}
