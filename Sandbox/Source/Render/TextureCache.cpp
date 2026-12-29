#include "TextureCache.hpp"

namespace
{
   constexpr void HashCombine( std::size_t &a_iSeed, const std::size_t a_iValue ) noexcept
   {
      static constexpr auto k_iSeedKey = 0x9e3779b97f4a7c15ull; // 2^64 / golden_ratio (1.618...)
      a_iSeed ^= a_iValue + k_iSeedKey + ( a_iSeed << 6 ) + ( a_iSeed >> 2 ); // mess up with a seed
   }
}

namespace MK::Render
{
   std::size_t TextureCache::KeyHash::operator()( const Key &a_Key ) const noexcept
   {
      std::size_t iSeed = std::hash<std::string>{}( a_Key.sPath );
      HashCombine( iSeed, std::hash<bool>{}( a_Key.desc.bSRGB ) );
      HashCombine( iSeed, std::hash<bool>{}( a_Key.desc.bFlipY ) );
      HashCombine( iSeed, std::hash<GLint>{}( a_Key.desc.eWrapS ) );
      HashCombine( iSeed, std::hash<GLint>{}( a_Key.desc.eWrapT ) );
      HashCombine( iSeed, std::hash<GLint>{}( a_Key.desc.eMinFilter ) );
      HashCombine( iSeed, std::hash<GLint>{}( a_Key.desc.eMagFilter ) );
      return iSeed;
   }

   auto TextureCache::Load( const std::string_view a_sImagePath, const TextureDesc &a_Desc ) -> std::shared_ptr<const Texture>
   {
      Key key{ std::string{ a_sImagePath }, a_Desc };
      if( const auto it = m_mTextures.find( key ); it != m_mTextures.cend() )
      {
         return it->second;
      }

      auto pTexture = std::make_shared<const Texture>( a_sImagePath, a_Desc ); // may throw, cache stays untouched
      m_mTextures.emplace( std::move( key ), pTexture );
      return pTexture;
   }

   auto TextureCache::ReleaseUnused() -> std::size_t
   {
      return std::erase_if( m_mTextures, []( const auto &a_Pair ) { return a_Pair.second.use_count() == 1; } );
   }

   void TextureCache::Clear() noexcept
   {
      m_mTextures.clear();
   }

   auto TextureCache::Size() const noexcept -> std::size_t
   {
      return m_mTextures.size();
   }
}
