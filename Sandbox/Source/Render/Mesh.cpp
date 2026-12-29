#include "Mesh.hpp"

#include "Shader.hpp"
#include "Camera.hpp"

Mesh::Mesh( std::vector<Vertex> a_aVertices, std::vector<GLuint> a_aIndices, std::vector<TextureBinding> a_aTextures )
   : m_aVertices( std::move( a_aVertices ) )
   , m_aIndices( std::move( a_aIndices ) )
   , m_aTextures( std::move( a_aTextures ) )
{
   m_VAO.Bind();

   VertexBuffer vbo{ m_aVertices };
   IndexBuffer ebo{ m_aIndices };

   m_VAO.LinkAttribute( vbo, 0, 3, GL_FLOAT, sizeof( Vertex ), (void *)0 );
   m_VAO.LinkAttribute( vbo, 1, 3, GL_FLOAT, sizeof( Vertex ), (void *)( 3 * sizeof( GLfloat ) ) );
   m_VAO.LinkAttribute( vbo, 2, 3, GL_FLOAT, sizeof( Vertex ), (void *)( 6 * sizeof( GLfloat ) ) );
   m_VAO.LinkAttribute( vbo, 3, 2, GL_FLOAT, sizeof( Vertex ), (void *)( 9 * sizeof( GLfloat ) ) );

   m_VAO.Unbind();
   vbo.Unbind();
   ebo.Unbind();
}

void Mesh::Draw( MK::Render::Shader &a_Shader, MK::Camera &a_Camera )
{
   a_Shader.Activate();
   m_VAO.Bind();

   // sampler -> unit mapping is fixed by the shader at link time, we only bind textures
   for( const TextureBinding &binding : m_aTextures )
   {
      if( const auto iUnit = a_Shader.GetTextureUnit( binding.sSamplerName ); iUnit and binding.pTexture )
      {
         binding.pTexture->Bind( *iUnit );
      }
   }
   a_Shader.SetUniform( "u_v3CameraPosition", a_Camera.GetPosition() );
   a_Camera.Matrix( a_Shader, "u_m4Camera" );
   GLCHECK( glDrawElements( GL_TRIANGLES, static_cast<GLsizei>( m_aIndices.size() ), GL_UNSIGNED_INT, 0 ) );
}
