import { lexCpp, mainRange, submissionSource, type Token } from "./submissionSource";

export type LegacySolution =
  | { status: "ready" | "already-clean"; source: string }
  | { status: "review"; reason: string; source?: string };

interface Span {
  start: number;
  end: number;
}

const standardHeaders = new Map([["_printf.h", "cstdio"], ["_stdlib.h", "cstdlib"]]);
const localNames = /^(?:jread_\w+|jprint(?:_\w+)?|jtimer|anyOrderEqual|coorEqual|listEqual|graphEqual|binaryTreeEqual|vectorDoubleEqual)$/;
const judgeTypes = new Set(["ListNode", "TreeNode", "NestedInteger"]);
const terminalColors = /^#\s*define\s+(KNRM|KRED|KGRN|KYEL|KBLU|KMAG|KCYN|KWHT)\s+"\\(?:x1[bB]|033)\[\d+(?:;\d+)*m"\s*$/;
const primitive = "(?:int|long(?: long)?|double|float|bool|char|(?:std :: )?string)";
const fixtureType = new RegExp(`^(?:(?:static|const|constexpr) )*(?:${primitive}|(?:std :: )?vector < (?:${primitive}|(?:std :: )?vector < ${primitive} >) >)$`);

function tokensOf(source: string): Token[] {
  return [...lexCpp(source)].filter(token => token.kind !== "comment");
}

function driverRanges(tokens: Token[]): { left: number; right: number }[] {
  const ranges: { left: number; right: number }[] = [];
  let depth = 0;
  for (let index = 0; index < tokens.length; index++) {
    const { text } = tokens[index];
    if (depth === 0 && text === "main") {
      const range = mainRange(tokens, index);
      if (range) {
        ranges.push(range);
        index = range.right;
        continue;
      }
    }
    if (text === "{") depth++;
    if (text === "}") depth--;
  }
  return ranges;
}

function removeSpans(source: string, spans: Span[]): string {
  let cleaned = "";
  let offset = 0;
  for (const span of spans.sort((a, b) => a.start - b.start)) {
    cleaned += source.slice(offset, span.start);
    offset = span.end;
  }
  return (cleaned + source.slice(offset)).trim();
}

// Only discard literal fixtures used by the driver and grouped after the
// algorithm. This deliberately excludes calls, user-defined constructors,
// macro-dependent initializers, and declarations used by helper code.
function literalFixture(tokens: Token[], constants = new Set<string>()): string | undefined {
  const equals = tokens.findIndex(token => token.text === "=");
  const name = tokens[equals - 1];
  if (equals < 2 || name?.kind !== "word" || tokens.at(-1)?.text !== ";") return;
  const type = tokens.slice(0, equals - 1).map(token => token.text).join(" ");
  if (!fixtureType.test(type)) return;
  const value = tokens.slice(equals + 1, -1);
  if (!value.length || !value.every(token => token.kind === "literal" ||
      /^(?:true|false|nullptr|[{},+-])$/.test(token.text) || constants.has(token.text))) return;
  return name.text;
}

function topLevelStatements(tokens: Token[], end: number): { start: number; end: number }[] {
  const statements: { start: number; end: number }[] = [];
  let depth = 0;
  let start = 0;
  for (let index = 0; index < end; index++) {
    const token = tokens[index];
    if (token.text === "{") depth++;
    if (token.text === "}") depth--;
    if (depth !== 0) continue;
    if (token.kind === "directive") {
      start = index + 1;
    } else if (token.text === ";") {
      statements.push({ start, end: index + 1 });
      start = index + 1;
    }
  }
  return statements;
}

function wordInDirective(token: Token, name: string): boolean {
  return token.kind === "directive" && token.text.match(/[A-Za-z_][A-Za-z0-9_]*/g)?.some(word => word === name) === true;
}

function hasTopLevelWord(tokens: Token[], name: string): boolean {
  let depth = 0;
  for (const token of tokens) {
    if (depth === 0 && token.text === name) return true;
    if (token.text === "{") depth++;
    if (token.text === "}") depth--;
  }
  return false;
}

function fixtureSpan(tokens: Token[], driver: { left: number; right: number }): Span | undefined {
  const driverTokens = tokens.slice(driver.left, driver.right + 1);
  const afterDriver = tokens.slice(driver.right + 1);
  const statements = topLevelStatements(tokens, driver.left);
  const constants = new Set<string>();
  for (const statement of statements) {
    const declaration = tokens.slice(statement.start, statement.end);
    if (/^(?:const|constexpr)$/.test(declaration[0]?.text ?? "") &&
        /^(?:int|long|double|float|bool|char)$/.test(declaration[1]?.text ?? "")) {
      const name = literalFixture(declaration);
      if (name) constants.add(name);
    }
  }
  let start = driver.left;
  for (const statement of statements.reverse()) {
    if (statement.end !== start) break;
    const name = literalFixture(tokens.slice(statement.start, statement.end), constants);
    if (!name || !driverTokens.some(token => token.text === name) ||
        hasTopLevelWord(tokens.slice(0, statement.start), name) ||
        afterDriver.some(token => token.text === name) ||
        tokens.some(token => wordInDirective(token, name))) break;
    start = statement.start;
  }
  if (start === driver.left) return;
  return { start: tokens[start].start, end: tokens[driver.left].start };
}

function needsTailReview(tokens: Token[]): boolean {
  let depth = 0;
  let inType = false;
  let lastType = -1;
  for (let index = 0; index < tokens.length; index++) {
    const { text } = tokens[index];
    if (depth === 0 && /^(?:struct|class)$/.test(text) && tokens[index + 1]?.kind === "word" &&
        /^[{:]/.test(tokens[index + 2]?.text ?? "")) inType = true;
    if (text === "{") depth++;
    if (text === "}" && --depth === 0 && inType) {
      inType = false;
      lastType = tokens[index + 1]?.text === ";" ? index + 1 : index;
    }
  }
  if (lastType < 0) return false;
  const tail = tokens.slice(lastType + 1).filter(token => token.kind !== "directive").map(token => token.text).join(" ");
  // This common performance initializer is part of the submitted solution,
  // even when it sits after the class.
  const streamSetup = "static const char _ = [ ] ( ) { ios_base :: sync_with_stdio ( false ) ; cin . tie ( nullptr ) ; cout . tie ( nullptr ) ; return 0 ; } ( ) ;";
  return Boolean(tail && tail !== streamSetup);
}

function hasActiveJudgeType(tokens: Token[]): string | undefined {
  let depth = 0;
  for (let index = 0; index < tokens.length; index++) {
    const word = tokens[index].text;
    const name = tokens[index + 1]?.text;
    if (depth === 0 && (word === "class" || word === "struct") && name &&
        judgeTypes.has(name) && /^[{:]/.test(tokens[index + 2]?.text ?? "")) return name;
    if (word === "{") depth++;
    if (word === "}") depth--;
  }
}

export function prepareLegacySolution(source: string): LegacySolution {
  try {
    const original = tokensOf(source);
    const drivers = driverRanges(original);
    if (drivers.length > 1) return { status: "review", reason: "More than one local main() was found." };

    const fixture = drivers.length === 1 ? fixtureSpan(original, drivers[0]) : undefined;
    const extracted = submissionSource(fixture ? removeSpans(source, [fixture]) : source);
    const tokens = tokensOf(extracted);
    const removals: Span[] = [];
    const replacements: { span: Span; text: string }[] = [];
    for (const token of tokens) {
      if (token.kind !== "directive") continue;
      const macro = terminalColors.exec(token.text);
      if (macro && !tokens.some(other => other !== token &&
        (other.text === macro[1] || wordInDirective(other, macro[1])))) {
        removals.push(token);
        continue;
      }
      const header = /^#\s*include\s*<([^>]+)>\s*$/.exec(token.text);
      const replacement = header && standardHeaders.get(header[1]);
      if (replacement) replacements.push({ span: token, text: `#include <${replacement}>` });
    }
    let cleaned = extracted;
    for (const edit of [...removals.map(span => ({ span, text: "" })), ...replacements]
      .sort((a, b) => b.span.start - a.span.start)) {
      let end = edit.span.end;
      if (!edit.text && cleaned[end] === "\n") end++;
      cleaned = cleaned.slice(0, edit.span.start) + edit.text + cleaned.slice(end);
    }
    cleaned = cleaned.trim() + "\n";
    const result = tokensOf(cleaned);
    if (result.some(token => token.kind === "word" && localNames.test(token.text))) {
      return { status: "review", source: cleaned, reason: "A local test utility is still referenced." };
    }
    if (result.some((token, index) => token.text === "main" && result[index + 1]?.text === "(")) {
      return { status: "review", source: cleaned, reason: "A main() reference remains in the extracted code." };
    }
    const judgeType = hasActiveJudgeType(result);
    if (judgeType) {
      return { status: "review", source: cleaned, reason: `An active ${judgeType} declaration may conflict with LeetCode’s judge type.` };
    }
    if (drivers.length && needsTailReview(result)) {
      return { status: "review", source: cleaned, reason: "Code remains between the solution class and the old driver. Review its purpose before removing it." };
    }
    if (drivers.length && result.some(token => token.kind === "word" && /^(?:printf|fprintf|cerr)$/.test(token.text))) {
      return { status: "review", source: cleaned, reason: "The extracted solution still writes debug output. Review those statements before sending it." };
    }
    return { status: cleaned.trim() === source.trim() ? "already-clean" : "ready", source: cleaned };
  } catch (error) {
    return { status: "review", reason: error instanceof Error ? error.message : String(error) };
  }
}
