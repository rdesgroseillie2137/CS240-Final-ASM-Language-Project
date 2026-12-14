import path from "node:path";
import fs from "node:fs/promises";
import { pathToFileURL } from "node:url";
import { FileBlob, PresentationFile } from "@oai/artifact-tool";

const skillDir = "/home/agent/.codex/skills/builtins/presentations";
const workspaceDir = process.cwd();
const candidatePath = path.join(workspaceDir, ".presentation-draft", "PRESENTATION-draft.pptx");
const finalPath = path.join(workspaceDir, "presentation_output", "PRESENTATION.pptx");
const presentation = await PresentationFile.importPptx(await FileBlob.load(candidatePath));
const { finalizePresentation } = await import(pathToFileURL(path.join(skillDir, "container_tools/artifact_tool_utils.mjs")).href);
const result = await finalizePresentation({
  workspaceDir,
  candidatePath,
  finalPath,
  pythonExecutable: "/opt/codex/runtimes/codex-primary-runtime/dependencies/python/bin/python3",
  integrityValidatorPath: path.join(skillDir, "container_tools/inspect_presentation_package_integrity.py"),
  layoutValidatorPath: path.join(skillDir, "container_tools/inspect_presentation_layout_geometry.py"),
  layoutArgs: ["--expected-slide-size-emu", "12192000,6858000", "--cover-role", "cover"],
  explicitTotalSlideCount: 5,
  requiredNativeTableOwnerSlides: [],
  requiredNativeChartOwnerSlides: [],
  fontPolicy: { basis: "design", families: ["Arial"] },
  verifyArtifactToolImport: true,
  receiptPath: path.join(workspaceDir, ".presentation-draft", "PRESENTATION.validation.json"),
});
console.log(JSON.stringify({finalPath, result}, null, 2));
