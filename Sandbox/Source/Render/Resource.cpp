#include "Resource.hpp"

namespace MK::Render
{
   namespace Helper
   {
      void DeleteProgram( const Handle a_Handle ) noexcept
      {
         GLCHECK( glDeleteProgram( a_Handle ) );
      }

      void DeleteShader( const Handle a_Handle ) noexcept
      {
         GLCHECK( glDeleteShader( a_Handle ) );
      }

      void DeleteTexture( const Handle a_Handle ) noexcept
      {
         GLCHECK( glDeleteTextures( 1, &a_Handle ) );
      }

      void DeleteBuffer( const Handle a_Handle ) noexcept
      {
         GLCHECK( glDeleteBuffers( 1, &a_Handle ) );
      }

      void DeleteVAO( const Handle a_Handle ) noexcept
      {
         GLCHECK( glDeleteVertexArrays( 1, &a_Handle ) );
      }
   }
}
