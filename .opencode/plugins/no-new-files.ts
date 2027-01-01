import fs from "node:fs";
import path from "node:path";
import type { Plugin } from "@opencode-ai/plugin";

export const NoNewFilesPlugin: Plugin = async ({ directory }) => {
    return {
        "tool.execute.before": async (input, output) => {
            if (input.tool !== "write") return;

            const filePath = output.args?.filePath;
            if (!filePath) return;

            const resolved = path.isAbsolute(filePath)
                ? filePath
                : path.resolve(directory, filePath);

            if (!fs.existsSync(resolved)) {
                throw new Error(`[BLOCKED] Neue Datei darf nicht erstellt werden: ${filePath}`);
            }
        },
    };
};
