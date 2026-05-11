/*
 * Audacity: A Digital Audio Editor
 */
#include "builtineffectsmetareader.h"

#include "framework/audio/common/audiotypes.h"

namespace au::effects {
BuiltinEffectsMetaReader::BuiltinEffectsMetaReader()
    : Au3AudioPluginMetaReader{m_builtinEffectsModule}
{
}

muse::audioplugins::AudioResourceType BuiltinEffectsMetaReader::metaType() const
{
    return std::string(muse::audio::NATIVE_EFFECT_TYPE_NAME);
}

bool BuiltinEffectsMetaReader::canReadMeta(const muse::io::path_t& pluginPath) const
{
    return pluginPath.toStdString().find("Built-in Effect:") == 0;
}
}
