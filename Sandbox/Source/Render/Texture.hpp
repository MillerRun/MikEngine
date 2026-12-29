#pragma once

#include <string_view>
#include "Resource.hpp"

namespace MK::Render
{
   /// Everything that affects how an image becomes a GL texture.
   /// Two loads of the same file with different descs are different textures.
   struct TextureDesc
   {
      bool bSRGB = false;  // true for color data (albedo/diffuse), false for data maps (normal, roughness, specular...)
      bool bFlipY = true;  // glTF textures expect false
      GLint eWrapS = GL_REPEAT;
      GLint eWrapT = GL_REPEAT;
      GLint eMinFilter = GL_LINEAR_MIPMAP_LINEAR;
      GLint eMagFilter = GL_LINEAR;

      [[nodiscard]] bool operator==( const TextureDesc & ) const noexcept = default;
   };

   class Texture final
   {
   public:
      /// a_sImagePath is relative to MK::File::GetDefaultPath()
      explicit Texture( const std::string_view a_sImagePath, const TextureDesc &a_Desc = {} );

      /// Binds texture to a given texture unit. Unit is decided by the shader (see Shader::GetTextureUnit)
      void Bind( const GLuint a_iUnit ) const;

      [[nodiscard]] auto Get() const noexcept -> Handle;
      [[nodiscard]] auto GetWidth() const noexcept -> int;
      [[nodiscard]] auto GetHeight() const noexcept -> int;
      [[nodiscard]] auto GetInternalFormat() const noexcept -> GLint;
      [[nodiscard]] auto GetDesc() const noexcept -> const TextureDesc &;

   private:
      TextureHandle m_Handle;
      TextureDesc m_Desc;
      int m_iWidth = 0;
      int m_iHeight = 0;
      GLint m_iInternalFormat = 0;
   };
}
