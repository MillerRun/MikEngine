#pragma once

#include "Window.hpp"
#include "Render/Camera.hpp"
#include "Render/TextureCache.hpp"
#include "Utils/Singleton.hpp"

#define ENGINE MK::Application::Get()

namespace MK
{
  class Application final : public MK::Utils::ISingleton<Application>
  {
     friend class MK::Utils::ISingleton<Application>;

  public:
    void Run();
    [[nodiscard]] auto GetWindow() const noexcept -> const Window&;
    [[nodiscard]] auto GetTextureCache() noexcept -> Render::TextureCache&;

  private:
    Application();
    void Update( const float dt );

  private:
    Window m_hWindow; // owns the GL context - keep it first so it's destroyed last
    Camera m_hCamera;
    Render::TextureCache m_TextureCache; // deletes GL textures - must be destroyed before m_hWindow
  };
}
