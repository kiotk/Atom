This example is currently tricky to run. It relies on precompiled assets,
but I've stripped everything unrelated to the renderer, focusing solely on the Atom renderer.

##What are our options?

##Option 1 (Immediate workaround):
Go to https://o3debinaries.org/, grab the latest O3DE version, and create a minimal project.
Let the Asset Processor run, then copy the Cache/pc folder to Atom\examples\Triangle\build\Release
to run the Triangle example.

##Option 2 (Future solutions):
We could provide zipped downloads of the necessary tools.
Alternatively, the last option is to modify the Asset Processor, which would be a separate project.

@kiotk
