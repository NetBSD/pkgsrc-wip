$NetBSD$

* Fix build without copilot-cli

--- build/lib/extensions.ts.orig	2026-12-01 22:46:00.000000000 +0000
+++ build/lib/extensions.ts
@@ -87,7 +87,8 @@ function fromLocal(extensionPath: string
 	let isBundled = false;
 
 	if (hasEsbuild) {
-		const typeCheckRoots = getBuildRootsForExtension(extensionPath);
+//		const typeCheckRoots = getBuildRootsForExtension(extensionPath);
+		const typeCheckRoots = []
 		input = esbuildScript?.typeCheckAfterBuild
 			? fromLocalEsbuild(extensionPath, esbuildConfigFileName, esbuildScript.args, () => Promise.all(typeCheckRoots.map(root => typeCheckExtension(root, forWeb))))
 			: merge(
@@ -116,9 +117,10 @@ function fromLocal(extensionPath: string
 }
 
 export function typeCheckExtension(extensionPath: string, forWeb: boolean): Promise<void> {
-	const tsconfigFileName = forWeb ? 'tsconfig.browser.json' : 'tsconfig.json';
-	const tsconfigPath = path.join(extensionPath, tsconfigFileName);
-	return spawnTsgo(tsconfigPath, { taskName: 'typechecking extension (tsgo)', noEmit: true });
+//	const tsconfigFileName = forWeb ? 'tsconfig.browser.json' : 'tsconfig.json';
+//	const tsconfigPath = path.join(extensionPath, tsconfigFileName);
+//	return spawnTsgo(tsconfigPath, { taskName: 'typechecking extension (tsgo)', noEmit: true });
+	return Promise.resolve();
 }
 
 export function typeCheckExtensionStream(extensionPath: string, forWeb: boolean): Stream {
