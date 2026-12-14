-- pier-hooks: synthetic events backed by native hook sources.
--
-- Neither LeviLamina nor vanilla offers a subscribable counterpart for these. Each TU
-- self-registers with one EventProvider; events sharing a detour call one cached installer.
-- Adding an event changes no table.
target("pier-hooks")
    pier_common("pier-hooks")
    set_kind("object")
    -- object and not static. Every TU in this package registers itself into the host
    -- SPI through a file-level static object and no external symbol references them.
    -- Inside a static library the linker drops such an object entirely, and the
    -- symptom is a capability that disappears silently (contract §1 rule 4). The
    -- `object-kind` check guards this.
    -- No dependency on pier-api. The two are sibling capability packages with no edge
    -- between them (contract §1 rule 1). Synthetic events are spliced into
    -- subscribe_event resolution through the host's spi::EventProvider, so the direction
    -- is registering into the host and not calling api, and pier-api does not appear
    -- here.
    add_deps("pier-abi", "pier-support", "pier-host")
    add_includedirs("include", {public = true})
    add_packages("levilamina")
    if is_config("target_type", "client") then
        add_files("src/engine/HookEvents.cpp", "src/engine/Payload.cpp", "src/engine/Profiler.cpp", "src/engine/TickControl.cpp",
                  "src/engine/TickStats.cpp", "src/player/GameModeEvent.cpp", "src/player/PlayerActions.cpp",
                  "src/world/blocks/BlockDestroyEvent.cpp", "src/world/blocks/BlockMotionEvents.cpp",
                  "src/world/blocks/Decoration.cpp", "src/world/environment/ExplosionEvent.cpp", "src/world/containers/HopperEvents.cpp",
                  "src/world/blocks/InteractionChecks.cpp", "src/world/containers/MachineItemCostEvent.cpp",
                  "src/world/entities/PortalPigZombieEvent.cpp", "src/world/environment/VillageTickEvent.cpp")
    else
        add_files("src/engine/*.cpp", "src/player/*.cpp",
                  "src/protect/*.cpp", "src/world/**.cpp")
    end
target_end()
