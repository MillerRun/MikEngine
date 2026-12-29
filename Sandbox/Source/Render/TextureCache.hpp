#pragma once

#include "Texture.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>

namespace MK::Render
{
   class TextureCache final
   {
   public:
      TextureCache() = default;
      TextureCache( const TextureCache & ) = delete;
      TextureCache &operator=( const TextureCache & ) = delete;

      [[nodiscard]] auto Load( const std::string_view a_sImagePath, const TextureDesc &a_Desc = {} ) -> std::shared_ptr<const Texture>;
      [[nodiscard]] auto Size() const noexcept -> std::size_t;

      auto ReleaseUnused() -> std::size_t;
      void Clear() noexcept;

   private:
      struct Key
      {
         std::string sPath;
         TextureDesc desc;

         [[nodiscard]] bool operator==( const Key & ) const noexcept = default;
      };

      struct KeyHash
      {
         [[nodiscard]] std::size_t operator()( const Key &a_Key ) const noexcept;
      };

      std::unordered_map<Key, std::shared_ptr<const Texture>, KeyHash> m_mTextures;
   };
}
