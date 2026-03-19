#include "audio_init.h"
#include "audioengine.h"
#include "Helpers/appsettings.h"

void ApplySavedAudioSelection() {
    AudioEngine::instance()->initialize();
    AppSettings s;
    AudioEngine::instance()->setSelectedInput(s.inputDeviceId());
    AudioEngine::instance()->setSelectedOutput(s.outputDeviceId());
}
