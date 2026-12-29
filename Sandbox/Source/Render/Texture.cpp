#include "Texture.hpp"

#include "Common.hpp"
#include "Utils/File.hpp"

#include <format>
#include <memory>
#include <stdexcept>
#include <string>
#include <stb/stb_image.h>

namespace
{
   struct ImageFormat
   {
      GLint iInternalFormat{};
      GLenum eFormatType{};
   };

   [[nodiscard]] constexpr auto DetectFormat( const int a_iChannels, const bool a_bSRGB ) -> ImageFormat
   {
      switch( a_iChannels )
      {
      case 1: return { GL_R8, GL_RED };
      case 2: return { GL_RG8, GL_RG };
      case 3: return { a_bSRGB ? GL_SRGB8 : GL_RGB8, GL_RGB };
      case 4: return { a_bSRGB ? GL_SRGB8_ALPHA8 : GL_RGBA8, GL_RGBA };
      }
      MKASSERT( false, "Unsupported channel count {}", a_iChannels );
      return { GL_RGBA8, GL_RGBA };
   }

   [[nodiscard]] constexpr bool UsesMipmaps( const GLint a_eMinFilter ) noexcept
   {
      return a_eMinFilter == GL_NEAREST_MIPMAP_NEAREST
         or a_eMinFilter == GL_LINEAR_MIPMAP_NEAREST
         or a_eMinFilter == GL_NEAREST_MIPMAP_LINEAR
         or a_eMinFilter == GL_LINEAR_MIPMAP_LINEAR;
   }

   using ImagePtr = std::unique_ptr<stbi_uc, decltype( &stbi_image_free )>;
}

namespace MK::Render
{
   Texture::Texture( const std::string_view a_sImagePath, const TextureDesc &a_Desc )
      : m_Desc( a_Desc )
   {
      const std::string sFullPath = MK::File::GetDefaultPath() + std::string{ a_sImagePath };

      int iChannels{};
      stbi_set_flip_vertically_on_load_thread( m_Desc.bFlipY );
      ImagePtr pPixels{ stbi_load( sFullPath.c_str(), &m_iWidth, &m_iHeight, &iChannels, STBI_default ), &stbi_image_free };
      if( not pPixels )
      {
         throw std::runtime_error( std::format( "Failed to load texture {}: {}", a_sImagePath, stbi_failure_reason() ) );
      }

      const ImageFormat fmt = DetectFormat( iChannels, m_Desc.bSRGB );
      m_iInternalFormat = fmt.iInternalFormat;

      GLuint iID{};
      GLCHECK( glGenTextures( 1, &iID ) );
      m_Handle = TextureHandle{ iID };

      // GL 3.3 has no DSA, so we have to bind to upload. Remember what was bound on the
      // currently active unit (and the unpack alignment) and restore it afterwards,
      // so creating a texture never disturbs bindings made by someone else.
      GLint iPrevBinding{}, iPrevAlignment{};
      GLCHECK( glGetIntegerv( GL_TEXTURE_BINDING_2D, &iPrevBinding ) );
      GLCHECK( glGetIntegerv( GL_UNPACK_ALIGNMENT, &iPrevAlignment ) );

      GLCHECK( glBindTexture( GL_TEXTURE_2D, this->Get() ) );
      GLCHECK( glPixelStorei( GL_UNPACK_ALIGNMENT, 1 ) ); // stb rows are tightly packed

      GLCHECK( glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, m_Desc.eMinFilter ) );
      GLCHECK( glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, m_Desc.eMagFilter ) );
      GLCHECK( glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, m_Desc.eWrapS ) );
      GLCHECK( glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, m_Desc.eWrapT ) );

      GLCHECK( glTexImage2D( GL_TEXTURE_2D, 0, fmt.iInternalFormat, m_iWidth, m_iHeight, 0, fmt.eFormatType, GL_UNSIGNED_BYTE, pPixels.get() ) );
      if( UsesMipmaps( m_Desc.eMinFilter ) )
      {
         GLCHECK( glGenerateMipmap( GL_TEXTURE_2D ) );
      }

      GLCHECK( glPixelStorei( GL_UNPACK_ALIGNMENT, iPrevAlignment ) );
      GLCHECK( glBindTexture( GL_TEXTURE_2D, static_cast<GLuint>( iPrevBinding ) ) );
   }

   void Texture::Bind( const GLuint a_iUnit ) const
   {
      GLCHECK( glActiveTexture( GL_TEXTURE0 + a_iUnit ) );
      GLCHECK( glBindTexture( GL_TEXTURE_2D, this->Get() ) );
   }

   auto Texture::Get() const noexcept -> Handle
   {
      return m_Handle.Get();
   }

   auto Texture::GetWidth() const noexcept -> int
   {
      return m_iWidth;
   }

   auto Texture::GetHeight() const noexcept -> int
   {
      return m_iHeight;
   }

   auto Texture::GetInternalFormat() const noexcept -> GLint
   {
      return m_iInternalFormat;
   }

   auto Texture::GetDesc() const noexcept -> const TextureDesc &
   {
      return m_Desc;
   }
}
