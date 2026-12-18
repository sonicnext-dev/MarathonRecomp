#include <api/Marathon.h>
#include <os/logger.h>
#include <user/config.h>
#include <app.h>
#include <sdl_listener.h>

static class UIToggleListener : public SDLEventListener
{
public:
    bool OnSDLEvent(SDL_Event* event) override
    {
        if (!AppMarathonRecomp::GetInstance() || !Config::ToggleUIOnF8)
            return false;

        switch (event->type)
        {
            case SDL_EVENT_KEY_DOWN:
            {
                if (event->key.key != SDLK_F8 || event->key.repeat)
                    break;

                AppMarathonRecomp::ms_RenderUI = !AppMarathonRecomp::ms_RenderUI;

                LOGFN("UI: {}", AppMarathonRecomp::ms_RenderUI ? "Enabled" : "Disabled");

                break;
            }
        }

        return false;
    }
}
g_uiToggleListener{};
