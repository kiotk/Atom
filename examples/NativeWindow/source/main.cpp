#include <AzCore/std/chrono/chrono.h>
#include <AzFramework/Windowing/NativeWindow.h>
#include <AzGameFramework/Application/GameApplication.h>
#include <AzFramework/Windowing/WindowBus.h>

class WindowCloseHandler
    : public AzFramework::WindowNotificationBus::Handler
{
public:
    void OnWindowClosed() override
    {
        AzFramework::ApplicationRequests::Bus::Broadcast(
            &AzFramework::ApplicationRequests::ExitMainLoop);
    }
};

int main(int argc, char *argv[])
{
    AzGameFramework::GameApplication app(argc, argv);
    app.SetConsoleModeSupported(false);

    AzGameFramework::GameApplication::StartupParameters startupParams;
    app.Start({}, startupParams);

    AzFramework::WindowStyleMasks masks{};
    AzFramework::WindowGeometry geometry(30, 30, 600, 400);
    auto nativeWindow = AZStd::make_unique<AzFramework::NativeWindow>(
        "Atom Window",
        geometry,
        masks);
    nativeWindow->Activate();

    WindowCloseHandler closeHandler;
    closeHandler.BusConnect(nativeWindow->GetWindowHandle());

    while (!app.WasExitMainLoopRequested())
    {
        app.PumpSystemEventLoopUntilEmpty();
        app.Tick();
        AZStd::this_thread::sleep_for(AZStd::chrono::milliseconds(16));
    }

    closeHandler.BusDisconnect();
    app.Stop();
    return 0;
}
