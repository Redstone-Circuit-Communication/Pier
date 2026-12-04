#pragma once

// Config.cpp uses LeviLamina's config header only as a transitive include for
// nlohmann::json. Keep this isolated test independent of LL reflection headers.
#include <nlohmann/json.hpp>