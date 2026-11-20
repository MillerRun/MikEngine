#pragma once

#include <glad/glad.h>
#include <vector>

#include "Common.hpp"
#include "Vertex.hpp"
#include "Resource.hpp"

enum class EBufferType : int
{
   VERTEX,
   INDEX,
};

template<EBufferType BufferType, typename TDataType>
class Buffer
{
public:
   explicit Buffer( const std::vector<TDataType>& a_aData, bool a_bDynamic = false )
   {
      GLuint iID{};
      GLCHECK( glGenBuffers( 1, &iID ) );
      m_Handle = MK::Render::BufferHandle{ iID };
      GLCHECK( glBindBuffer( GetBufferTarget(), this->Get() ) );
      GLCHECK( glBufferData( GetBufferTarget(), a_aData.size() * sizeof( TDataType ), a_aData.data(), a_bDynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW));
   }

   void Bind();
   void Unbind();
   [[nodiscard]] auto Get() const noexcept -> MK::Render::Handle
   {
      return m_Handle.Get();
   }

private:
   [[nodiscard]] static constexpr
   int GetBufferTarget()
   {
      if constexpr( BufferType == EBufferType::VERTEX )
         return GL_ARRAY_BUFFER;
      else if constexpr( BufferType == EBufferType::INDEX )
         return GL_ELEMENT_ARRAY_BUFFER;
      else
         return GL_ARRAY_BUFFER;
   }

private:
   MK::Render::BufferHandle m_Handle;
};

template<EBufferType BufferType, typename TDataType>
void Buffer<BufferType, TDataType>::Bind()
{
   GLCHECK( glBindBuffer( GetBufferTarget(), this->Get() ) );
}

template<EBufferType BufferType, typename TDataType>
void Buffer<BufferType, TDataType>::Unbind()
{
   GLCHECK( glBindBuffer( GetBufferTarget(), 0 ) );
}

using VertexBuffer = Buffer<EBufferType::VERTEX, Vertex>;
using IndexBuffer = Buffer<EBufferType::INDEX, GLuint>;