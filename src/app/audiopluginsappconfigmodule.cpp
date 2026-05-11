/*
* Audacity: A Digital Audio Editor
*/
#include "audiopluginsappconfigmodule.h"

#include "modularity/ioc.h"

#include "global/serialization/json.h"

#include "audioplugins/iknownaudiopluginsmigrationregister.h"

using namespace au::app;
using namespace muse::audioplugins;

static const std::string mname("audiopluginsappconfig");

std::string AudioPluginsAppConfigModule::moduleName() const
{
    return mname;
}

void AudioPluginsAppConfigModule::resolveImports()
{
    auto migrations = muse::modularity::globalIoc()->resolve<IKnownAudioPluginsMigrationRegister>(moduleName());
    if (!migrations) {
        return;
    }

    // v0 → v1: hasNativeEditorSupport moved from a top-level meta field
    // into meta.attributes (string "true"/"false").
    migrations->registerMigration(0, [](const muse::JsonArray& plugins) {
        muse::JsonArray out;
        for (size_t i = 0; i < plugins.size(); ++i) {
            muse::JsonObject obj = plugins.at(i).toObject();
            muse::JsonObject meta = obj.value("meta").toObject();
            if (meta.contains("hasNativeEditorSupport")) {
                muse::JsonObject attrs;
                if (meta.contains("attributes")) {
                    attrs = meta.value("attributes").toObject();
                }
                const bool b = meta.value("hasNativeEditorSupport").toBool();
                attrs.set("hasNativeEditorSupport", b ? std::string("true") : std::string("false"));
                meta.set("attributes", attrs);

                // JsonObject has no remove(); rebuild without the legacy key.
                muse::JsonObject metaWithoutLegacy;
                for (const std::string& k : meta.keys()) {
                    if (k == "hasNativeEditorSupport") {
                        continue;
                    }
                    metaWithoutLegacy.set(k, meta.value(k));
                }
                obj.set("meta", metaWithoutLegacy);
            }
            out << obj;
        }
        return out;
    });

    // v1 → v2: replace the boolean `enabled` flag with a `state` string
    // ("Validated" / "Error"). errorCode is preserved.
    migrations->registerMigration(1, [](const muse::JsonArray& plugins) {
        muse::JsonArray out;
        for (size_t i = 0; i < plugins.size(); ++i) {
            muse::JsonObject obj = plugins.at(i).toObject();
            const bool enabled = obj.value("enabled").toBool();
            obj.set("state", enabled ? std::string("Validated") : std::string("Error"));

            muse::JsonObject rebuilt;
            for (const std::string& k : obj.keys()) {
                if (k == "enabled") {
                    continue;
                }
                rebuilt.set(k, obj.value(k));
            }
            out << rebuilt;
        }
        return out;
    });
}
