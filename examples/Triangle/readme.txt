This example needs precompiled assets to run.
The repository contains only pure Atom source code,
all tools, assets, and extras have been stripped out.

## [Windows Setup]
   Download:
   https://github.com/kiotk/Atom/releases
   AssetProcessorTools.zip

   Verify the download in PowerShell:
   (Get-FileHash AssetProcessorTools.zip -Algorithm SHA256).Hash.ToLower()

   Open the folder AssetProcessorTools and adjust the paths in scripts\AtomProcessorTool.bat if needed.
   .\scripts\AtomProcessorTool.bat and let it run. It will take a few minutes the first time.

   When it finishes, copy the Cache folder from:
   AssetProcessorTools\AssetTemplate\Cache into Atom\examples\Triangle\build\Debug\

   Run the example:
   Atom\examples\Triangle\build\Debug\Triangle.exe

## [Debian GNU/Linux]
   mkdir -p $HOME/o3de
   wget -O "$HOME/o3de/o3de_2510_0.deb" https://o3debinaries.org/main/Latest/Linux/o3de_2510_0.deb
   cd $HOME/o3de
   ar x o3de_2510_0.deb
   mkdir -p bin lib
   tar -xzf data.tar.gz -C ./ --strip-components=4 ./opt/O3DE/25.10/bin
   tar -xzf data.tar.gz -C ./ --strip-components=4 ./opt/O3DE/25.10/lib
   wget -c https://github.com/kiotk/Atom/releases/download/v1.0.0/AssetProcessorTools.zip
   unzip AssetProcessorTools.zip

   chmod +x ./AssetProcessorTools/scripts/AtomProcessorTool.sh
   ./AssetProcessorTools/scripts/AtomProcessorTool.sh

  #clean up
  rm ./AssetProcessorTools/*.dll ./AssetProcessorTools/*.exe
  rm ./o3de_2510_0.deb ./*.tar.gz ./*.zip debian-binary _gpgbuilder

  Copy the Cache folder into: examples/Triangle/build/


### Option 2:
  Go to https://o3debinaries.org, grab the latest O3DE version. 
  Disconnect from the Internet! 
  Start installation if you are on Windows.
  Use scripts\AtomProcessorTool.bat for Windows or scripts/AtomProcessorTool.sh for Debian GNU/Linux.
  Let the Asset Processor run, then copy the Cache folder to the directory containing the Triangle executable.

### Option 3 (Future solutions):
  The last option is to modify the Asset Processor, which would be a separate project.

@kiotk
