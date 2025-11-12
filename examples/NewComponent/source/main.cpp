// Debug tracing and logging
#include <AzCore/Debug/Trace.h>
// Custom components
#include <AzCore/Component/Component.h>
// Serialization...
#include <AzCore/Serialization/SerializeContext.h>
// Standard time utilities
#include <AzCore/std/chrono/chrono.h>
// The application lifecycle...
#include <AzGameFramework/Application/GameApplication.h>

// This example demonstrates the component lifecycle methods

// A custom component class that inherits from the base AZ::Component
class NewComponent : public AZ::Component
{
public:
    // AZ_COMPONENT macro connects this C++ class to the reflection system, assigning a unique UUID and class name
    AZ_COMPONENT(NewComponent, "{12345678-1234-1234-1234-123456789ABC}");

    // The reflection context (e.g., SerializeContext, BehaviorContext)
    static void Reflect(AZ::ReflectContext *context)
    {
        if (auto serializeContext = azrtti_cast<AZ::SerializeContext *>(context))
        {
            // Register the class and its version number with the serialization system.
            serializeContext->Class<NewComponent, AZ::Component>()
                ->Version(1);
        }
    }

    // Called once when the entity is being set up, before Activate
    void Init() override
    {
        AZ_Printf("[NewComponent]", "Hello from NewComponent! (Init)\n");
    }

    // Called when the component is active and ready to participate in gameplay
    void Activate() override
    {
        AZ_Printf("[NewComponent]", "NewComponent activated!\n");
    }

    // Called when the component is being shut down or removed
    void Deactivate() override
    {
        AZ_Printf("[NewComponent]", "NewComponent deactivated!\n");
    }
};

int main(int argc, char *argv[])
{
    AzGameFramework::GameApplication app(argc, argv);

    // Register all custom component descriptors before starting the application.
    app.RegisterComponentDescriptor(NewComponent::CreateDescriptor());

    // Start the application's core systems...
    AzGameFramework::GameApplication::StartupParameters startupParams;
    app.Start({}, startupParams);

    AZ_Printf("", "-----------------------------\n");

    // Entities are containers for components. We dynamically create one here.
    AZ::Entity *entity = aznew AZ::Entity("Sample Entity");
    entity->CreateComponent<NewComponent>();
    entity->Init();
    entity->Activate();

    app.Tick();
    app.Tick();
    app.Tick();
    app.Tick();
    app.Tick();
    app.Tick();

    // Shutdown sequence
    entity->Deactivate();

    AZ_Printf("", "-----------------------------\n");

    delete entity; // Don't forget to delete!

    app.Stop();
    return 0;
}
