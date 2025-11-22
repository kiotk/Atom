This example needs precompiled assets to run.
The repository contains only pure Atom source code,
all tools, assets, and extras have been stripped out.

### Option 1:
1. Download:
   https://github.com/kiotk/Atom/releases
   AssetProcessorTools-Win.zip
2. Verify the download in PowerShell:
   (Get-FileHash AssetProcessorTools-Win.zip -Algorithm SHA256).Hash.ToLower()
4. Open the folder AssetProcessorTools
   adjust the paths in scripts\AtomProcessorTool.bat if needed.
   .\scripts\AtomProcessorTool.bat and let it run. It will take a few minutes the first time.
5. When it finishes, copy the whole Cache folder from:
   AssetProcessorTools\AssetTemplate\Cache
   -> into
   Atom\examples\Triangle\build\Debug\Cache
6. Run the example:
   Atom\examples\Triangle\build\Debug\Triangle.exe

### Option 2:
Go to https://o3debinaries.org, grab the latest O3DE version, and create a minimal project.
Let the Asset Processor run, then copy the Cache/pc folder to Atom\examples\Triangle\build\Debug
to run the Triangle example.

### Option 3 (Future solutions):
The last option is to modify the Asset Processor, which would be a separate project.

@kiotk
