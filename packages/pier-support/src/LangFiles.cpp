/** LangFiles.cpp: the embedded English JSON catalog. */
#include "pier/support/lang_files.h"

#include <string_view>

namespace pier {
namespace {
constexpr std::string_view kEnUS[] = {
    "{",
    "  \"dim.height.generator_mismatch\": \"'{}': the spec asks for heigh"
    "t {}..{} with the engine's {} generator, which is written for {}..{}"
    "; the generator's own range is used, and blocks saved under the old "
    "range are not reachable\",",
    "  \"dim.structures.symbol_missing\": \"{} not found; custom {} dimen"
    "sions generate no structures\",",
    "  \"dim.structures.none\": \"'{}': the engine functions that fill a "
    "generator's structure feature registry are not in this build, so thi"
    "s dimension generates its terrain without structures. The alternativ"
    "e is a generator holding every structure set in the game with nothin"
    "g behind any of them to place\",",
    "  \"dim.resolve.host_registry\": \"resolving '{}' (id {}) out of the"
    " host registry; the engine name table has no entry for it, which is "
    "why a teleport used to land in place\",",
    "  \"dim.factory.building\": \"the factory for '{}' is building the d"
    "imension for id {}\",",
    "  \"dim.supplied.by\": \"'{}': terrain supplied by '{}'\",",
    "  \"dim.supplied.missing\": \"'{}' has no terrain this session: its "
    "spec says the terrain comes from a mod and no mod registered it. The"
    " chunks already generated stay where they are; the world is void unt"
    "il that mod is loaded again\",",
    "  \"lang.loaded\": \"language {} ({}): {} key(s) from {}\",",
    "  \"lang.source.builtin\": \"the lines shipped with this host\",",
    "  \"lang.pick.config\": \"named in config.json\",",
    "  \"lang.pick.engine\": \"auto, following the engine\",",
    "  \"lang.no_file\": \"there is no lang/{}.json, so every line falls "
    "back to English; copy en_US.json to that name to start a translation"
    "\",",
    "  \"dim.height.set\": \"'{}': definition set to height {}..{}\",",
    "  \"dim.registered\": \"'{}' built through the factory and registere"
    "d as id {}, registry id {}\",",
    "  \"dim.ready\": \"'{}' ready with id {}\",",
    "  \"dim.terrain.layers\": \"'{}': layered terrain, {} layer(s){}\",",
    "  \"dim.terrain.layers.grid\": \", on a grid\",",
    "  \"dim.terrain.end\": \"'{}': end generator\",",
    "  \"host.ready\": \"ready, ABI v{}, api table {} bytes, built {} {}"
    "\",",
    "  \"conf.seeded\": \"{} did not exist; a default one has been writte"
    "n\",",
    "  \"conf.seed_failed\": \"{} could not be written; the defaults appl"
    "y this run and the next start tries again\",",
    "  \"conf.unreadable\": \"{} cannot be opened. Every setting is at it"
    "s default this run, so a mod named in mods.disabled loads as usual\""
    ",",
    "  \"conf.parse_failed\": \"{} is not valid JSON. Every setting is at"
    " its default this run, so a mod named in mods.disabled loads as usua"
    "l\",",
    "  \"conf.bad_type\": \"'{}' wants {}, and the value written there is"
    " ignored\",",
    "  \"conf.bad_entry\": \"'{}' holds an entry that is not text, and th"
    "at entry alone is ignored\",",
    "  \"conf.clamped\": \"'{}' was {}, which is outside {}..{}; {} is us"
    "ed\",",
    "  \"adopt.loaded\": \"{} names the dependency \\\"{}\\\" in its mani"
    "fest, so LeviLamina refused it, and Pier has found and loaded it. Th"
    "e official name is \\\"{}\\\": correct it in {}, or LeviLamina refus"
    "es it again on the next start\",",
    "  \"adopt.loaded_via\": \"{} depends on {}, which names the dependen"
    "cy \\\"{}\\\", so LeviLamina refused both, and Pier has found and lo"
    "aded {} as well. Correcting the manifest of the mod that names it le"
    "ts both load normally\",",
    "  \"adopt.failed\": \"{} names the dependency \\\"{}\\\", and Pier t"
    "ried to load it in place of LeviLamina, which failed: {}\",",
    "  \"adopt.stuck\": \"{} was not loaded, because {}, which it depends"
    " on, failed to load\",",
    "  \"native.disabled\": \"Pier has not enabled this feature: check wh"
    "ether native_detour is true in {}\",",
    "  \"native.unhook_failed\": \"native detour {} of {} could not be re"
    "moved before its dll is unmapped; a call into it after this point la"
    "nds in freed memory\",",
    "  \"mod.disabled\": \"'{}' is named in mods.disabled in config.json,"
    " so this host will not load it\",",
    "  \"hooks.disabled\": \"synthetic event '{}' is named in hooks.disab"
    "led, so the subscription from '{}' is refused rather than answered w"
    "ith a handle that never fires\",",
    "  \"api.forms.1\": \"ticket={} -> {}\",",
    "  \"api.forms.2\": \"SimpleForm \\\"{}\\\" has no buttons\",",
    "  \"api.forms.3\": \"simple ticket={} with {} button(s)\",",
    "  \"api.forms.4\": \"player {} returned button index {} out of range"
    " of {}, treated as a cancel\",",
    "  \"api.forms.5\": \"slider \\\"{}\\\" default {} is not on the step"
    " grid of [{}, {}], adjusted to {}\",",
    "  \"api.forms.6\": \"a {} control has no name and cannot be read fro"
    "m the result\",",
    "  \"api.forms.7\": \"name \\\"{}\\\" is duplicated, the later contro"
    "l overwrites the earlier\",",
    "  \"api.forms.8\": \"{} \\\"{}\\\" has no options and was skipped\",",
    "  \"api.forms.9\": \"{} \\\"{}\\\" default index {} is out of range "
    "of {}, reset to 0\",",
    "  \"api.forms.10\": \"custom ticket={} choice controls: [{}]\",",
    "  \"api.forms.11\": \"{} = <{}> {}\",",
    "  \"api.forms.12\": \"\\\"{}\\\" returned text \\\"{}\\\" that is no"
    "t among the options, the index is left to the caller\",",
    "  \"api.forms.13\": \"\\\"{}\\\" returned index {} out of range of {"
    "}\",",
    "  \"api.forms.14\": \"player {} returned slider \\\"{}\\\" value {} "
    "outside [{}, {}] step {}, clamped to {}\",",
    "  \"api.forms.15\": \"form_send: building the form threw: {}\",",
    "  \"api.forms.16\": \"form_send: building the form threw an unknown "
    "exception\",",
    "  \"api.money.1\": \"money_listen_* callback {:p} belongs to no load"
    "ed pier mod, so it cannot be cleaned up on unload and lives until th"
    "e process exits\",",
    "  \"api.money_guard.1\": \"LegacyMoney mod \\\"{}\\\" is enabled "
    "but does not provide the LLMoney exports Pier requires ({}"
    "); money::* entry points are disabled for this session. Ch"
    "eck LegacyMoney/Pier version compatibility.\",",
    "  \"api.players.1\": \"{} for player {} refused: the player has not "
    "finished joining. Writing abilities before the client is initialized"
    " desynchronizes them until the player rejoins; write after the playe"
    "r has fully joined\",",
    "  \"api.players.2\": \"setPlayerAbility read back a different value "
    "after writing idx={} want={}, so the bit did not take effect; the us"
    "ual cause is writing an ability bit from PlayerJoinEvent, before the"
    " player's ability layers exist. Write it a second or two after join,"
    " or not at all. A current state has been resent to the client\",",
    "  \"api.players.3\": \"setPlayerAbility on idx={} pushed the permiss"
    "ion level from {} to {} and it has been restored; this indicates the"
    " engine behavior changed\",",
    "  \"api.players.4\": \"sidebar payload has fewer than two lines, obj"
    "ective and title are required\",",
    "  \"api.players.5\": \"sidebar objective is empty\",",
    "  \"api.players.6\": \"sidebar createPacket(RemoveObjective) returne"
    "d null\",",
    "  \"api.players.7\": \"sidebar createPacket(SetDisplayObjective) ret"
    "urned null\",",
    "  \"api.players.8\": \"sidebar createPacket(SetScore) returned null"
    "\",",
    "  \"api.players.9\": \"sidebar createPacket(SetScore) returned null"
    "\",",
    "  \"api.bridge.1\": \"dimension {} is a custom dimension id, but the"
    " dimensions package is not compiled into this host; only the three v"
    "anilla dimensions are recognized\",",
    "  \"api.bridge.2\": \"dimension {} is a custom dimension id, but the"
    " dimensions package is not compiled into this host; the name cannot "
    "be resolved\",",
    "  \"api.bus.1\": \"topic '{}' exceeded nesting depth {}, innermost p"
    "ublish dropped; this is a publish cycle, where a subscriber of this "
    "topic publishes it again, either directly or through another topic t"
    "hat loops back\",",
    "  \"api.scheduler.1\": \"'{}' was unloaded with {} pending task(s), "
    "all dropped; a mod is expected to cancel its own timers through sche"
    "dule_cancel in on_disable or on_unload\",",
    "  \"api.services.1\": \"'{}' exceeded call depth {}, innermost call "
    "refused; this is a call cycle, where the provider of this service ca"
    "lls it again, either directly or through another service that loops "
    "back\",",
    "  \"api.services.2\": \"'{}' threw an exception across the FFI bound"
    "ary\",",
    "  \"api.packet_hooks.1\": \"header decode disagrees with Packet::get"
    "Id(), decoded {} but the packet reports {}; the header layout of thi"
    "s BDS version changed, interception has degraded to passing every pa"
    "cket through, report this line to the host maintainers\",",
    "  \"api.packet_hooks.2\": \"a mod callback threw, its verdict was fo"
    "rced to PASS; this warning prints once, the exception above prints e"
    "very time\",",
    "  \"api.packet_hooks.3\": \"packet_hook_register_ids: id {} is outsi"
    "de the ten-bit range of the wire header and is ignored\",",
    "  \"api.packets.1\": \"spawn_particle_for: dimension {} does not fit"
    " the single-byte dimension id of SpawnParticleEffectPacket and is tr"
    "uncated to {}; a targeted particle in a custom dimension may not app"
    "ear, use spawn_particle instead\",",
    "  \"api.commands.1\": \"{} '{}' was refused: the engine has no comma"
    "nd registry yet. Register from on_enable rather than on_load, and if"
    " that is already the case, wait for the server to reach Running befo"
    "re calling\",",
    "  \"api.commands.2\": \"command parameter '{}': Bedrock parsed kind "
    "{} but it has no serialization branch\",",
    "  \"api.extras.1\": \"level_set_biome refused, area of {} columns ex"
    "ceeds the limit of {}; split the call\",",
    "  \"api.edit.1\": \"edit_fill_region refused, a box of {} cells exce"
    "eds the limit of {}; fill in slices\",",
    "  \"api.gap_fill.1\": \"level_delete_key refused, key length {} does"
    " not match the chunk key layout of 9, 10, 13 or 14 bytes\",",
    "  \"api.world.1\": \"scan_region_indexed refused, a region of {} cel"
    "ls exceeds the limit of {}; scan in blocks\",",
    "  \"api.world.2\": \"scan_region refused, a region of {} cells excee"
    "ds the limit of {}; scan in blocks\",",
    "  \"dim.utils.1\": \"{} has mHeightRange {}..{} ({} subchunks) while"
    " the definition sent to the client says {}..{} ({} subchunks); the t"
    "wo disagree, subchunk requests are judged out of range and no block "
    "data reaches the client. Corrected in place to {}..{}\",",
    "  \"dim.custom_dimension_manager.1\": \"dimension {} in a player sav"
    "e is unavailable, resetting the spawn point\",",
    "  \"dim.custom_dimension_manager.2\": \"'{}' was about to be registe"
    "red under key {} while it is dimension {}; using {}, because the key"
    " it was given belongs to another dimension and storing it there woul"
    "d destroy that one\",",
    "  \"dim.custom_dimension_manager.3\": \"{} was not sent into '{}' (i"
    "d {}): it was registered after they joined, so their client has no d"
    "efinition for it and would not have loaded it\",",
    "  \"dim.custom_dimension_manager.4\": \"dimension_config: '{}' has i"
    "d {}, below the first usable custom dimension id {}; the entry keeps"
    " its data and is reallocated on registration. Anything built in it u"
    "nder the old id stays in the save and will not appear in the new dim"
    "ension\",",
    "  \"dim.custom_dimension_manager.5\": \"dimension_config: id {} is d"
    "eclared by '{}' and by {}. '{}' loses the number and is reallocated "
    "on registration; anything it saved under id {} belongs to the other "
    "dimension now and will not be reachable. Sort this out in dimension_"
    "config.json before running either of them\",",
    "  \"dim.custom_dimension_manager.6\": \"dimension_config: the data o"
    "f '{}' (id {}) could not be read; the id is kept and the data is reg"
    "enerated at registration\",",
    "  \"dim.custom_dimension_manager.7\": \"'{}' is not a dimension this"
    " host knows, so there is nothing to retire\",",
    "  \"dim.custom_dimension_manager.8\": \"writing dimension_config.jso"
    "n failed; '{}' is retired in memory and will come back on the next b"
    "oot\",",
    "  \"dim.custom_dimension_manager.9\": \"'{}' retired: removed from d"
    "imension_config.json and not registered again; its chunks stay in th"
    "e save and the id is not reused\",",
    "  \"dim.custom_dimension_manager.10\": \"'{}' lost its data, regener"
    "ating it and keeping id {}\",",
    "  \"dim.custom_dimension_manager.11\": \"the factory for '{}' was ca"
    "lled before its id was fixed and the engine does not know it either;"
    " refusing to build the dimension rather than using a default that wo"
    "uld most likely be the overworld, 0\",",
    "  \"dim.custom_dimension_manager.12\": \"the factory for '{}' was ca"
    "lled for id {} while an instance is already there; handing back the "
    "one in use rather than building a second\",",
    "  \"dim.custom_dimension_manager.13\": \"'{}' could not be registere"
    "d natively through the engine DimensionManager, so registration fail"
    "ed and no fake-dimension fallback is attempted; check the registerCu"
    "stomDimension lines above for whether Level was ready and whether Di"
    "mensionDefinitionGroup accepted the definition\",",
    "  \"dim.custom_dimension_manager.14\": \"'{}': the config records id"
    " {} while the engine allocated {}; the engine wins\",",
    "  \"dim.custom_dimension_manager.15\": \"writing dimension_config.js"
    "on failed; '{}' may receive a new id on the next boot\",",
    "  \"dim.custom_dimension_manager.16\": \"'{}' failed to register its"
    " command enum; the dimension works, but /execute in cannot use its n"
    "ame\",",
    "  \"dim.custom_dimension_manager.17\": \"'{}' (id {}) is not present"
    " in the engine DimensionManager, so teleporting will fail; the engin"
    "e read back: {}\",",
    "  \"dim.custom_dimension_manager.18\": \"the self-check for '{}' thr"
    "ew; a failed self-check does not affect the dimension itself\",",
    "  \"dim.custom_dimension_manager.19\": \"'{}' registered but no inst"
    "ance could be built, registration failed\",",
    "  \"dim.custom_dimension_manager.20\": \"the ledger id of '{}' is {}"
    " while the instance the engine built reports {}; teleporting a playe"
    "r into {} would make the engine throw on a chunk thread and abort, s"
    "o registration failed\",",
    "  \"dim.dimension_rules.1\": \"set_dimension_rule(dim={}, rule={}): "
    "the rule number is outside the range [0,{}) this host supports and i"
    "s ignored; if the rule is new, the mod was built against a newer ABI"
    " and the pier host needs upgrading\",",
    "  \"dim.dimension_rules.2\": \"removing a spawned mob for a dimensio"
    "n rule threw, dim {}\",",
    "  \"dim.dimension_rules.3\": \"the hook for {} did not install (code"
    " {}), so the dimension rules that rely on it have no effect\",",
    "  \"dim.native_dimensions.1\": \"diagnostic override active: the hei"
    "ght advertised to the client is {}..{} while the server still uses {"
    "}..{}; this exists only to locate a subchunk index mismatch, unset b"
    "oth variables once done\",",
    "  \"dim.native_dimensions.2\": \"'{}': the definition reads as id {}"
    " where {} was registered, so the definition fields are not where the"
    "y are expected and none of them will be written; the dimension keeps"
    " whatever height the engine gave it\",",
    "  \"dim.native_dimensions.3\": \"'{}': the engine has no definition "
    "for this name right after registering one, so its height and generat"
    "or cannot be made to agree with the dimension\",",
    "  \"dim.native_dimensions.4\": \"'{}': the definition did not take t"
    "he height {}..{}; the dimension and the engine disagree about its sh"
    "ape and entering it is not safe\",",
    "  \"dim.native_dimensions.5\": \"reading the dimension definition gr"
    "oup threw: {}\",",
    "  \"dim.native_dimensions.6\": \"reading the dimension definition gr"
    "oup threw an unknown exception\",",
    "  \"dim.native_dimensions.7\": \"'{}': the engine built this dimensi"
    "on with registry id {} while its dimension id is {}. Its name is not"
    " in the engine's name table, which is the only thing that maps betwe"
    "en the two, so the constructor had nothing to read. The registry is "
    "keyed by the first number, so leaving it would put this dimension in"
    " slot {} and destroy whatever is in it; it is set to {} instead\",",
    "  \"dim.native_dimensions.8\": \"'{}' was not registered: Level is n"
    "ot open\",",
    "  \"dim.native_dimensions.9\": \"custom dimensions are unavailable o"
    "n this engine: the dimension definition group cannot be read, so no "
    "id can be obtained and the ones a save already holds cannot be found"
    " again. Every other capability of the mod is unaffected\",",
    "  \"dim.native_dimensions.10\": \"'{}' was not registered; a mod tha"
    "t needs it has to treat md_add_dimension returning -1 as the dimensi"
    "on not existing\",",
    "  \"dim.native_dimensions.11\": \"'{}' is in the definition group as"
    " id {} but the instance could not be built; using the definition's i"
    "d\",",
    "  \"dim.native_dimensions.12\": \"'{}' was not registered: Dimension"
    "DefinitionGroup did not accept the definition\",",
    "  \"dim.native_dimensions.13\": \"'{}' was not registered: registrat"
    "ion threw: {}\",",
    "  \"dim.native_dimensions.14\": \"'{}' was not registered: registrat"
    "ion threw an unknown exception\",",
    "  \"dim.native_dimensions.15\": \"'{}': the definition and the facto"
    "ry went in but the instance could not be built, so no id can be conf"
    "irmed and the registration is reported as failed\",",
    "  \"dim.native_dimensions.16\": \"'{}': suggested id {} but the engi"
    "ne assigned {}; going with the engine\",",
    "  \"dim.native_dimensions.17\": \"asking the engine whether id {} al"
    "ready has an instance threw: {}. Nothing will be built for it, becau"
    "se building over a live dimension destroys the one in use\",",
    "  \"dim.native_dimensions.18\": \"asking the engine whether id {} al"
    "ready has an instance threw. Nothing will be built for it, because b"
    "uilding over a live dimension destroys the one in use\",",
    "  \"dim.native_dimensions.19\": \"buildAndRegister('{}', id {}): an "
    "instance is already registered under this id, so the existing one is"
    " returned and nothing is built\",",
    "  \"dim.native_dimensions.20\": \"buildAndRegister('{}'): the dimens"
    "ion factory is null\",",
    "  \"dim.native_dimensions.21\": \"buildAndRegister('{}'): DimensionF"
    "actory::create returned empty, so the closure in mFactoryMap refused"
    " to build it\",",
    "  \"dim.native_dimensions.22\": \"buildAndRegister('{}'): the built "
    "dimension is null\",",
    "  \"dim.native_dimensions.23\": \"buildAndRegister('{}'): the factor"
    "y built the dimension as id {} while it is being registered as id {}"
    "; refusing to register it under a key that is not its own id. The in"
    "stance is released\",",
    "  \"dim.native_dimensions.24\": \"'{}': the registry id would not ta"
    "ke the value {} and still reads {}; refusing to register, because th"
    "e slot it would go into belongs to another dimension\",",
    "  \"dim.native_dimensions.25\": \"the overworld is gone from the lev"
    "el after registering '{}' as id {}. It holds: {}. Stop the server ra"
    "ther than let anyone join\",",
    "  \"dim.native_dimensions.26\": \"buildAndRegister('{}'): registerDi"
    "mension(id {}) returned an empty reference while the level is holdin"
    "g this dimension, so the registration took and the return value is w"
    "hat is unreliable\",",
    "  \"dim.native_dimensions.27\": \"buildAndRegister('{}'): registerDi"
    "mension(id {}) returned an empty reference while an instance is ther"
    "e; going by the instance\",",
    "  \"dim.native_dimensions.28\": \"buildAndRegister('{}'): registerDi"
    "mension(id {}) stored nothing, so this dimension is not available. T"
    "he level holds: {}. The instance is kept rather than released, becau"
    "se the engine was told about it while it was being initialized and w"
    "ould follow those references into freed memory\",",
    "  \"dim.native_dimensions.29\": \"buildAndRegister('{}') threw: {}\""
    ",",
    "  \"dim.native_dimensions.30\": \"buildAndRegister('{}') threw an un"
    "known exception\",",
    "  \"dim.native_dimensions.31\": \"getOrCreateByName('{}'): Level is "
    "not open\",",
    "  \"dim.native_dimensions.32\": \"getOrCreateByName('{}'): the defin"
    "ition group has it as id {}, and neither the two getOrCreateDimensio"
    "n overloads nor building it through DimensionFactory worked; the lin"
    "es above say which step gave out\",",
    "  \"dim.native_dimensions.33\": \"getOrCreateByName('{}'): the defin"
    "ition group does not have this name, so nothing registered it and th"
    "ere is no id to build it with\",",
    "  \"dim.cell_confine.1\": \"the merge group exceeds {} cells, walked"
    " from {};{}, so the crossing decision refuses everything in this gro"
    "up; this is not a configuration problem, since at that size the ques"
    "tion of one area has no affordable answer and a protection decision "
    "must refuse when it does not know\",",
    "  \"dim.cell_confine.2\": \"dimension {} received a merge table of {"
    "} entries before a cell grid was registered and it was ignored; the "
    "order is the grid first, then the merge table\",",
    "  \"dim.cell_confine.3\": \"installing the Actor::move detour failed"
    " with status {}; the usual cause is a mismatch between the BDS or Le"
    "viLamina version this loader was linked against and the one the serv"
    "er runs, so a symbol address resolved wrongly. Actor crossing is now"
    " entirely unconfined; the piston path is unaffected, since it hooks "
    "a different symbol\",",
    "  \"dim.supplied_generator.1\": \"'{}' did not fill chunk ({}, {}) a"
    "nd this dimension is generating air. Said once; the mod that owns it"
    " is '{}'\",",
    "  \"dim.supplied_generator.2\": \"chunk ({}, {}) failed the Generati"
    "ng to Generated transition; it will not be sent\",",
    "  \"dim.template_generator.1\": \"biome '{}' is not in the registry "
    "any more; using minecraft:plains for this session\",",
    "  \"dim.template_generator.2\": \"chunk ({}, {}) failed the Generati"
    "ng to Generated transition; it will not be sent\",",
    "  \"dim.volume_generator.1\": \"biome '{}' is not in the registry an"
    "y more; using minecraft:plains for this session\",",
    "  \"dim.volume_generator.2\": \"chunk ({}, {}) failed the Generating"
    " to Generated transition; it will not be sent\",",
    "  \"dim.bridge.1\": \"'{}' resolved to id {} from the config mirror "
    "rather than the engine dimension table; the two have drifted apart, "
    "so teleports and block writes may land in the wrong place, check the"
    " dimension registrations in the save\",",
    "  \"dim.bridge.2\": \"no name for dimension {}: the registration led"
    "ger, the engine dimension table and the config mirror all lack it; r"
    "egistered are: {}\",",
    "  \"dim.bridge.3\": \"dimension {} has no resolvable name, so no ins"
    "tance can be built; registered are: {}\",",
    "  \"dim.bridge.4\": \"refusing to provide a BlockSource for dimensio"
    "n {}: the ledger calls it '{}', but the instance the engine built un"
    "der that name reports id {}. The ledger and the engine have drifted "
    "apart, and continuing would either write blocks into the wrong dimen"
    "sion or abort on a chunk thread during a teleport\",",
    "  \"dim.chunk_trace.1\": \"PIER_TRACE_CHUNK_DIM='{}' is not an integ"
    "er, using the default of custom dimensions only, id 3 and above\",",
    "  \"dim.chunk_trace.2\": \"dim={} chunk=({}, {}) readOnly={} total={"
    "}\",",
    "  \"dim.chunk_trace.3\": \"[try   ] dim={} chunk=({}, {}) {} -> {} s"
    "ucceeded\",",
    "  \"dim.chunk_trace.4\": \"send region center=({}, {}, {}) radius={}"
    " blocks (about {} chunks) sent this session={}\",",
    "  \"dim.chunk_trace.5\": \"[send  ] dim={} chunk=({}, {}) sent to th"
    "e client, total={}\",",
    "  \"dim.chunk_trace.6\": \"[send -] dim={} chunk=({}, {}) not sent t"
    "his time, still queued, total={}\",",
    "  \"dim.chunk_trace.7\": \"sending the dimension definition table to"
    " the client, {} entries:\",",
    "  \"dim.chunk_trace.8\": \"'{}' id={} height={}..{} generator={}\",",
    "  \"dim.chunk_trace.9\": \"the definition table is empty, so the cli"
    "ent learns of no custom dimension and the chunks of those dimensions"
    " are dropped on arrival\",",
    "  \"dim.chunk_trace.10\": \"reading the dimension definition table f"
    "ailed; the packet itself is unaffected\",",
    "  \"dim.chunk_trace.11\": \"dim={} chunk=({}, {}) subchunks={} clien"
    "tMustRequest={} requestLimit={} payloadBytes={} cache={} cacheEntrie"
    "s={}\",",
    "  \"dim.chunk_trace.12\": \"reading the chunk packet failed; the pac"
    "ket itself is unaffected\",",
    "  \"dim.chunk_trace.13\": \"dim={} center=({}, {}, {}) entries={} | "
    "success={} allAir={} noSuchChunk={} wrongDimension={} noSuchPlayer={"
    "} outOfRange={} undefined={}\",",
    "  \"dim.chunk_trace.14\": \"dim={} had subchunk requests refused, so"
    " that block data never reaches the client and the player sees empty "
    "space; the line above says which kind\",",
    "  \"dim.chunk_trace.15\": \"reading the subchunk reply failed; the p"
    "acket itself is unaffected\",",
    "  \"dim.chunk_trace.16\": \"chunk tracing is on (PIER_TRACE_CHUNK=1,"
    " dimension filter {}); the log volume is large, turn it off once the"
    " investigation is done\",",
    "  \"dim.chunk_trace.17\": \"packet totals: {} LevelChunkPacket, {} S"
    "ubChunkPacket\",",
    "  \"dim.chunk_trace.18\": \"{} LevelChunkPacket were sent and not a "
    "single SubChunkPacket; either the client never requested subchunks o"
    "r the requests were consumed elsewhere. No block data ever left the "
    "server\",",
    "  \"dim.chunk_trace.19\": \"tracing finished: {} creations, {} state"
    " transitions, {} reached Loaded, {} sent to clients, {} left queued "
    "and unsent\",",
    "  \"dim.chunk_trace.20\": \"{} chunks reached Loaded on the server a"
    "nd none was sent through NetworkChunkPublisher, so the fault is on t"
    "he send side and not the generation side; check the [region] lines a"
    "bove for a sensible center and radius and for the dimension id being"
    " this dimension\",",
    "  \"dim.slots.1\": \"'{}' refused: biome '{}' is not in the registry"
    ". Custom biomes come from a behavior pack loaded before mods; check "
    "the pack and the spelling\",",
    "  \"dim.slots.2\": \"add_dimension('{}'): {}\",",
    "  \"dim.slots.3\": \"add_dimension('{}') refused: the spec could not"
    " be read (see the lines above). The dimension was not created; a wro"
    "ng spec persists with the dimension and terrain generated from it ca"
    "nnot be regenerated\",",
    "  \"dim.slots.4\": \"add_dimension('{}') refused: a {} terrain is re"
    "gistered through md_add_dimension_pack, which verifies the pack befo"
    "re the spec is stored\",",
    "  \"dim.slots.5\": \"add_dimension('{}') refused: the payload has no"
    " terrain section, which means the terrain comes from the calling mod"
    "; use md_add_dimension_generated\",",
    "  \"dim.slots.6\": \"add_dimension('{}') threw: {}. The spec was: {}"
    "\",",
    "  \"dim.slots.7\": \"add_dimension_pack('{}', '{}'): {}\",",
    "  \"dim.slots.8\": \"add_dimension_pack('{}') refused with {}; nothi"
    "ng was stored\",",
    "  \"dim.slots.9\": \"add_dimension_pack('{}'): {}\",",
    "  \"dim.slots.10\": \"add_dimension_pack('{}'): the spec names pack "
    "'{}' and the call names '{}'; the call wins\",",
    "  \"dim.slots.11\": \"add_dimension_pack('{}'): parameters or roles "
    "differ from the stored ones; the stored ones apply\",",
    "  \"dim.slots.12\": \"add_dimension_pack('{}'): a volume pack takes "
    "no parameters or roles; the given ones are dropped\",",
    "  \"dim.slots.13\": \"add_dimension_pack('{}'): the height is taken "
    "from the pack, [{}, {})\",",
    "  \"dim.slots.14\": \"add_dimension_generated('{}'): {}\",",
    "  \"dim.slots.15\": \"add_dimension_generated('{}') refused: the spe"
    "c carries a terrain section, and this slot does not read one. Accept"
    "ing a field that is ignored is how a spec comes to describe a world "
    "nobody generates\",",
    "  \"dim.slots.16\": \"add_dimension_generated('{}'): {}\",",
    "  \"dim.slots.17\": \"add_dimension_generated('{}') threw: {}. The s"
    "pec was: {}\",",
    "  \"dim.spec_dimension.1\": \"StructureFeatureRegistry::addStructure"
    "Feature<EndCityFeature> not found; custom end dimensions generate no"
    " end cities\",",
    "  \"dim.spec_dimension.2\": \"'{}': {}\",",
    "  \"dim.spec_dimension.3\": \"'{}': the stored spec could not be rea"
    "d, generating a void. The terrain differs from what was chosen at cr"
    "eation; fix dimension_config.json and restart\",",
    "  \"dim.spec_dimension.4\": \"'{}': the {} generator needs its own b"
    "iome and neither the level's override nor the vanilla name is in the"
    " biome registry; generating a void instead, because that generator k"
    "eeps the biome it is handed and has no other source for one\",",
    "  \"dim.spec_dimension.5\": \"'{}': engine_terrain is 0b in its terr"
    "ain, so the engine's {} generator is not used and this dimension is "
    "a void under the sky it asked for. Set that field to 1b in dimension"
    "_config.json, or drop it, for the terrain the template chose\",",
    "  \"dim.spec_dimension.6\": \"'{}' has a native generator {} with no"
    " branch; this is a bug\",",
    "  \"dim.spec_dimension.7\": \"'{}' has no terrain this session: its "
    "spec says the terrain comes from a mod and no mod registered it. The"
    " chunks already generated stay where they are; the world is void unt"
    "il that mod is loaded again\",",
    "  \"dim.spec_dimension.8\": \"'{}': {}\",",
    "  \"dim.spec_dimension.9\": \"'{}': the layered terrain could not be"
    " built; generating a void for this session\",",
    "  \"dim.spec_dimension.10\": \"'{}': the stored terrain is of a kind"
    " this generator does not build; generating a void\",",
    "  \"dim.spec_dimension.11\": \"'{}': pack '{}': {}\",",
    "  \"dim.spec_dimension.12\": \"'{}': the terrain pack cannot be moun"
    "ted (status {}); generating a void for this session\",",
    "  \"hooks.hook_events.1\": \"a mod callback for a synthetic event th"
    "rew and was contained; this warning prints once, the exception above"
    " prints every time\",",
    "  \"hooks.hook_events.2\": \"write-back SNBT for synthetic event '{}"
    "' failed to parse, treated as not cancelled: {}\",",
    "  \"hooks.hook_events.3\": \"two subscribers of '{}' asked for diffe"
    "rent redirects; keeping the first\",",
    "  \"hooks.hook_events.4\": \"synthetic event '{}': the native detour"
    " failed to install, so the subscription is refused rather than letti"
    "ng a mod assume it is active\",",
    "  \"hooks.hook_events.5\": \"a reply to synthetic event '{}' had a k"
    "eep element that is not a list of three integers [x, y, z]; it was s"
    "kipped, so that cell is not kept\",",
    "  \"hooks.eat_event.1\": \"[hooks/EatEvent] the Player::completeUsin"
    "gItem detour failed to install with code={}\",",
    "  \"hooks.sleep_event.1\": \"[hooks/SleepEvent] the Player::$startSl"
    "eepInBed detour failed to install with code={}\",",
    "  \"hooks.slot_change_event.1\": \"[hooks/SlotChangeEvent] the Playe"
    "r::setSelectedSlot detour failed to install with code={}\",",
    "  \"hooks.armor_stand_event.1\": \"[hooks/ArmorStandEvent] the Armor"
    "Stand::_trySwapItem detour failed to install with code={}, so equipm"
    "ent on an armor stand is unprotected\",",
    "  \"hooks.drop_item_event.1\": \"[hooks/DropItemEvent] {} fired with"
    " no subscriber at all, def.live() is false, so the native detour is "
    "installed while the other side never subscribed to 'PlayerDropItemEv"
    "ent'; check the startup log for a failed subscription to that event"
    "\",",
    "  \"hooks.item_frame_event.1\": \"[hooks/ItemFrameEvent] the ItemFra"
    "meBlock::$attack detour failed to install with code={}, so items in "
    "an item frame are unprotected\",",
    "  \"hooks.pressure_plate_event.1\": \"[hooks/PressurePlateEvent] a d"
    "etour failed to install (codes: {} {} {} {}), so the subscription is"
    " refused\",",
    "  \"hooks.hopper_item_events.1\": \"[hooks/HopperItemEvents] a detou"
    "r failed to install (codes: {} {} {} {}), so the subscription is ref"
    "used\",",
    "  \"hooks.respawn_anchor_events.1\": \"[hooks/RespawnAnchorEvents] t"
    "he RespawnAnchorBlock::use detour failed to install with code={}\",",
    "  \"hooks.explosion_blocks_event.1\": \"[hooks/ExplosionBlocksEvent]"
    " a detour failed to install (codes: {} {}), so the subscription is r"
    "efused\",",
    "  \"hooks.portal_pig_zombie_event.1\": \"[hooks/PortalPigZombieEvent"
    "] a detour failed to install (codes: {} {}), so the subscription is "
    "refused\",",
    "  \"hooks.close_container_event.1\": \"[hooks/CloseContainerEvent] a"
    " detour failed to install (codes: {} {}), so the subscription is ref"
    "used\",",
    "  \"hooks.transform_event.1\": \"[hooks/TransformEvent] a detour fai"
    "led to install (codes: {} {}), so the subscription is refused\",",
    "  \"hooks.request_item_action_event.1\": \"[hooks/RequestItemActionE"
    "vent] a detour failed to install (codes: {} {} {}), so the subscript"
    "ion is refused\",",
    "  \"hooks.projectile_hit_events.1\": \"[hooks/ProjectileHitEvents] t"
    "he ProjectileComponent::onHit detour failed to install with code={}"
    "\",",
    "  \"hooks.block_destroy_event.1\": \"[hooks/BlockDestroyEvent] the L"
    "evel::$destroyBlock detour failed to install with code={}, so destru"
    "ction from non-player sources such as endermen, withers, explosions "
    "and commands is entirely unprotected\",",
    "  \"hooks.chest_pair_event.1\": \"[hooks/ChestPairEvent] the ChestBl"
    "ockActor::_tryToPairWith detour failed to install with code={}\",",
    "  \"hooks.explosion_event.1\": \"[hooks/ExplosionEvent] the Explosio"
    "n::explode detour failed to install with code={}, so explosion prote"
    "ction is inactive\",",
    "  \"hooks.farmland_decay_event.1\": \"[hooks/FarmlandDecayEvent] the"
    " FarmBlock::$transformOnFall detour failed to install with code={}\""
    ",",
    "  \"hooks.liquid_flow_event.1\": \"[hooks/LiquidFlowEvent] the Liqui"
    "dBlock::_trySpreadTo detour failed to install with code={}\",",
    "  \"hooks.piston_push_event.1\": \"[hooks/PistonPushEvent] the Pisto"
    "nBlockActor::_checkAttachedBlocks detour failed to install with code"
    "={}, so cross-plot piston pushes and pulls are unprotected\",",
    "  \"hooks.spawn_item_actor_event.1\": \"[hooks/SpawnItemActorEvent] "
    "the Spawner::$spawnItem detour failed to install with code={}\",",
    "  \"hooks.weather_change_event.1\": \"[hooks/WeatherChangeEvent] the"
    " Level::$updateWeather detour failed to install with code={}\",",
    "  \"host.mod_host.1\": \"loading '{}': built against ABI v{}, host p"
    "rovides v{} (additive superset)\",",
    "  \"lane.lane.1\": \"'{}' still has {} call(s) inside it after 5s; u"
    "nloading anyway. A consumer is wedged in a lane call, and the dylib "
    "is about to be unmapped beneath it\",",
    "  \"lane.lane.2\": \"'{}' retired with {} lease(s) still outstanding"
    ", released on behalf of the consumers; a consumer mod is expected to"
    " drop its lane handles before unload and at least one did not\",",
    "  \"lane.lane.3\": \"publish refused, PierLaneDesc is smaller than t"
    "he host expects ({} < {}); the mod was built against an older ABI\",",
    "  \"lane.lane.4\": \"publish refused, protocol {} does not match the"
    " host's {}; only this lane is affected, the mod still loads and cons"
    "umers fall back to the service channel\",",
    "  \"lane.lane.5\": \"publish refused, fingerprint 0 is reserved\",",
    "  \"lane.lane.6\": \"'{}' is already published by mod '{}', second p"
    "ublisher refused\",",
    "  \"host.mod_host.threw\": \"'{}' let an exception out of {}; it is "
    "treated as a refusal\",",
    "  \"watchdog.on\": \"watchdog on: a mod holding a thread {} ms is na"
    "med in a warning, and one holding it {} ms at runtime or {} ms durin"
    "g shutdown ends the process (0 turns that step off)\",",
    "  \"watchdog.off\": \"watchdog off (config.json watchdog.enabled is "
    "false); a mod that hangs a thread hangs the server with it\",",
    "  \"watchdog.unknown_mod\": \"a mod that has since unloaded\",",
    "  \"watchdog.slow\": \"'{}' has held thread {} inside {} for {} ms\""
    ",",
    "  \"watchdog.returned\": \"'{}' returned from {} after about {} ms\""
    ",",
    "  \"watchdog.debugger\": \"'{}' is past the limit inside {} ({}); a "
    "debugger is attached, so the process is left running\",",
    "  \"watchdog.hang\": \"'{}' has held thread {} inside {} for {} ms, "
    "past the {} limit of {} ms; ending the process with exit code {} so "
    "it can be restarted\",",
    "  \"watchdog.phase.runtime\": \"runtime\",",
    "  \"watchdog.phase.shutdown\": \"shutdown\"",
    "}",
};
} // namespace

std::string builtinEnglishJson() {
  std::string out;
  for (auto line : kEnUS) {
    out.append(line);
    out.push_back('\n');
  }
  return out;
}
} // namespace pier
