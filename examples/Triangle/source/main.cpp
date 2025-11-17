#include <AzCore/Console/IConsole.h>
#include <AzCore/Debug/Trace.h>
#include <AzCore/IO/Path/Path.h>
#include <AzCore/Math/Color.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/Math/MatrixUtils.h>
#include <AzCore/Settings/SettingsRegistryMergeUtils.h>
#include <AzCore/Asset/AssetManagerBus.h>

#include <AzFramework/Asset/AssetCatalogBus.h>
#include <AzFramework/Windowing/WindowBus.h>

#include <AzGameFramework/Application/GameApplication.h>

#include <Atom/Bootstrap/BootstrapNotificationBus.h>

#include <Atom/RPI.Public/AuxGeom/AuxGeomDraw.h>
#include <Atom/RPI.Public/AuxGeom/AuxGeomFeatureProcessorInterface.h>
#include <Atom/RPI.Public/RPISystemInterface.h>
#include <Atom/RPI.Public/RenderPipeline.h>
#include <Atom/RPI.Public/Scene.h>
#include <Atom/RPI.Public/SceneBus.h>
#include <Atom/RPI.Public/Pass/PassFilter.h>
#include <Atom/RPI.Public/Pass/PassSystemInterface.h>
#include <Atom/RPI.Public/View.h>
#include <Atom/RHI.Reflect/ClearValue.h>

// This example demonstrates how to draw a triangle.
// TODO: @kiotk Add additional examples, keeping them simple (KISS principle)

class Renderer
    : public AZ::Render::Bootstrap::NotificationBus::Handler,
      public AZ::RPI::SceneNotificationBus::Handler
{
public:
    AZ_RTTI(Renderer, "{57312879-580C-4BC7-A153-D4E9C0DDCBDA}",
            AZ::Render::Bootstrap::NotificationBus::Handler,
            AZ::RPI::SceneNotificationBus::Handler);

    void Connect()
    {
        AZ::Render::Bootstrap::NotificationBus::Handler::BusConnect();
    }

    void Disconnect()
    {
        AZ::RPI::SceneNotificationBus::Handler::BusDisconnect();
        AZ::Render::Bootstrap::NotificationBus::Handler::BusDisconnect();
    }

    void SetBackgroundColor(const AZ::Color &color)
    {
        if (!m_scene)
        {
            return;
        }

        const AZ::RHI::ClearValue clearValue = AZ::RHI::ClearValue::CreateVector4Float(
            color.GetR(), color.GetG(), color.GetB(), color.GetA());

        AZ::RPI::PassFilter passFilter;

        auto setClearValue = [&](AZ::RPI::Pass *pass) -> AZ::RPI::PassFilterExecutionFlow
        {
            AZ::Name slotName("SpecularOutput");
            if (auto binding = pass->FindAttachmentBinding(slotName))
            {
                binding->m_unifiedScopeDesc.m_loadStoreAction.m_clearValue = clearValue;
            }
            return AZ::RPI::PassFilterExecutionFlow::ContinueVisitingPasses;
        };

        passFilter = AZ::RPI::PassFilter::CreateWithTemplateName(AZ::Name("ForwardPassTemplate"), m_scene);
        AZ::RPI::PassSystemInterface::Get()->ForEachPass(passFilter, setClearValue);

        passFilter = AZ::RPI::PassFilter::CreateWithTemplateName(AZ::Name("ForwardMSAAPassTemplate"), m_scene);
        AZ::RPI::PassSystemInterface::Get()->ForEachPass(passFilter, setClearValue);
    }

    void OnBootstrapSceneReady(AZ::RPI::Scene *scene) override
    {
        m_scene = scene;
        m_sceneReady = true;

        AZ::RPI::SceneNotificationBus::Handler::BusConnect(scene->GetId());

        AZ_Printf("[Atom]", "Scene is ready!");

        auto pipelines = scene->GetRenderPipelines();
        AZ_Printf("[Atom]", "Number of render pipelines: %zu", pipelines.size());

        for (const auto &pipeline : pipelines)
        {
            AZ_Printf("[Atom]", "Pipeline: %s", pipeline->GetId().GetCStr());
            auto auxGeomPass = pipeline->FindFirstPass(AZ::Name("AuxGeomPass"));
            if (auxGeomPass)
            {
                AZ_Printf("[Atom]", "Is AuxGeomPass enabled?: %s", auxGeomPass->IsEnabled() ? "true" : "false");
            }
        }

        auto viewPtr = AZ::RPI::View::CreateView(AZ::Name("MainCamera"), AZ::RPI::View::UsageCamera);

        AZ::Vector3 cameraPos(0.0f, -10.0f, 5.0f);
        AZ::Vector3 targetPos(0.0f, 0.0f, 5.0f);
        AZ::Matrix3x4 cameraTransform = AZ::Matrix3x4::CreateLookAt(cameraPos, targetPos);
        viewPtr->SetCameraTransform(cameraTransform);

        if (!pipelines.empty())
        {
            pipelines[0]->SetDefaultView(viewPtr);
        }
    }

    void OnBeginPrepareRender() override
    {
        if (!m_sceneReady || !m_scene)
        {
            return;
        }

        auto auxGeom = m_scene->GetFeatureProcessor<AZ::RPI::AuxGeomFeatureProcessorInterface>();
        if (!auxGeom)
        {
            return;
        }

        auto drawQueue = auxGeom->GetDrawQueue();
        if (!drawQueue)
        {
            return;
        }

        AZ::Vector3 verts[3] = {AZ::Vector3(0.5f, 0.75f, 0.0f),
                                AZ::Vector3(0.25f, 0.25f, 0.0f),
                                AZ::Vector3(0.75f, 0.25f, 0.0f)};

        AZ::RPI::AuxGeomDraw::AuxGeomDynamicDrawArguments drawArgs;
        drawArgs.m_verts = verts;
        drawArgs.m_vertCount = 3;

        AZ::Color color = AZ::Color(1.0f, 0.6f, 0.0f, 1.0f);
        drawArgs.m_colors = &color;
        drawArgs.m_colorCount = 1;
        drawArgs.m_opacityType = AZ::RPI::AuxGeomDraw::OpacityType::Opaque;
        drawArgs.m_viewProjectionOverrideIndex = drawQueue->GetOrAdd2DViewProjOverride();

        drawQueue->DrawTriangles(drawArgs);
    }

    void OnRenderPipelineChanged(AZ::RPI::RenderPipeline *pipeline,
                                 AZ::RPI::SceneNotification::RenderPipelineChangeType changeType) override
    {
        if (changeType == AZ::RPI::SceneNotification::RenderPipelineChangeType::Added ||
            changeType == AZ::RPI::SceneNotification::RenderPipelineChangeType::PassChanged)
        {
            SetBackgroundColor(AZ::Color(0.85f, 0.93f, 1.0f, 1.0f));
        }
    }

    bool m_sceneReady = false;
    AZ::RPI::Scene *m_scene = nullptr;
};

int main(int argc, char *argv[])
{
    AzGameFramework::GameApplication app(argc, argv);

    if (auto console = AZ::Interface<AZ::IConsole>::Get())
    {
        console->PerformCommand("r_width 600");
        console->PerformCommand("r_height 400");
    }

    if (auto settingsRegistry = AZ::SettingsRegistry::Get())
    {
        settingsRegistry->Set(
            AZ::SettingsRegistryMergeUtils::BootstrapSettingsRootKey + AZStd::string("/wait_for_connect"), AZ::s64{0});
        settingsRegistry->Set("/O3DE/InputSystem/Mouse/CaptureMouseCursor", false);
    }

    AZ::ComponentApplication::Descriptor appDescriptor;
    appDescriptor.m_useExistingAllocator = false;
    appDescriptor.m_enableScriptReflection = false;
    appDescriptor.m_modules = {
        #if defined(AZ_PLATFORM_WINDOWS)
        {"Atom_RHI_DX12.Private"},
        #endif
        {"Atom_RHI_Null.Private"},
        {"Atom_RHI_Vulkan.Private"},
        {"Atom_Feature_Common"},
        {"Atom_RHI.Private"},
        {"Atom_RPI.Private"},
        {"Atom_Bootstrap"},
        {"Atom_Component_DebugCamera"}};

    AzGameFramework::GameApplication::StartupParameters startupParameters;
    startupParameters.m_loadStaticModules = true;
    startupParameters.m_loadDynamicModules = true;
    startupParameters.m_loadAssetCatalog = true; // ./build/Release/Cache/pc

    app.Start(appDescriptor, startupParameters);
    app.PumpSystemEventLoopUntilEmpty();
    app.Tick();

    AZ::RPI::RPISystemInterface *rpiSystem = AZ::RPI::RPISystemInterface::Get();

    Renderer renderer;
    renderer.Connect();

    while (!app.WasExitMainLoopRequested())
    {
        app.PumpSystemEventLoopUntilEmpty();
        app.Tick();

        if (rpiSystem)
        {
            rpiSystem->RenderTick();
        }

        AZStd::this_thread::sleep_for(AZStd::chrono::milliseconds(16));
    }

    renderer.Disconnect();
    app.Stop();
    return 0;
}
