import { execFile } from "node:child_process";
import { mkdtemp, readFile, rm, writeFile } from "node:fs/promises";
import { tmpdir } from "node:os";
import { basename, join } from "node:path";
import { promisify } from "node:util";

const exec = promisify(execFile);

export async function runExistingDriver(
  root: string, file: string, code: string, compiler: string, signal: AbortSignal
): Promise<{ stdout: string; stderr: string }> {
  const id = /^([0-9]+)\.cpp$/.exec(basename(file))?.[1];
  if (!id) throw new Error("Open an existing numeric C++ solution to run its test driver.");
  if (/\btestcases\//.test(code)) {
    const cases = await Promise.all(["in", "out"].map(kind =>
      readFile(join(root, "testcases", `${id}_${kind}.txt`), "utf8").catch(error => {
        if (error.code === "ENOENT") throw new Error(`Missing testcases/${id}_${kind}.txt.`);
        throw error;
      })
    ));
    if (cases.some(content => !content.trim())) {
      throw new Error("The existing driver needs nonempty input and expected output files.");
    }
  }
  const temp = await mkdtemp(join(tmpdir(), "leetcode-driver-"));
  try {
    const source = join(temp, basename(file));
    const binary = join(temp, "solution");
    await writeFile(source, code);
    const util = /#\s*include\s*"Jutil\.h"/.test(code) ? [join(root, "Jutil.cpp")] : [];
    const options = { cwd: root, signal, maxBuffer: 1024 * 1024 };
    try {
      await exec(compiler, ["-std=c++23", "-O2", "-I", root, source, ...util, "-o", binary], {
        ...options, timeout: 30_000
      });
    } catch (error) {
      if (signal.aborted) throw error;
      throw new Error(`Compilation failed.\n${(error as { stderr?: string }).stderr || (error as Error).message}`);
    }
    return await exec(binary, [], { ...options, timeout: 10_000 });
  } finally {
    await rm(temp, { recursive: true, force: true });
  }
}
