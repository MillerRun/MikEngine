#pragma once

#include <glad/glad.h>
#include "Buffer.hpp"
#include "Resource.hpp"

class VAO
{
public:
   VAO();

   void LinkAttribute( VertexBuffer& a_VBO
      , GLuint a_iLayout
      , GLuint a_iSize
      , GLenum a_eType
      , GLsizei a_iStride
      , void* a_pOffset
   );
   void Bind();
   void Unbind();
   [[nodiscard]] auto Get() const noexcept -> MK::Render::Handle;

private:
   MK::Render::VAOHandle m_Handle;
};
