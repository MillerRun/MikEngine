#pragma once

#include <memory>
#include <string>
#include <vector>

#include "VAO.hpp"
#include "Texture.hpp"

namespace MK
{
   class Camera;

   namespace Render
   {
      class Shader;
   }
}

/// Which texture goes into which sampler. Temporary - this is what a Material will own.
struct TextureBinding
{
   std::string sSamplerName;
   std::shared_ptr<const MK::Render::Texture> pTexture;
};

class Mesh
{
public:
   explicit Mesh( std::vector<Vertex> a_aVertices, std::vector<GLuint> a_aIndices, std::vector<TextureBinding> a_aTextures = {} );

   void Draw( MK::Render::Shader &a_Shader, MK::Camera &a_Camera );

private:
   std::vector<Vertex> m_aVertices;
   std::vector<GLuint> m_aIndices;
   std::vector<TextureBinding> m_aTextures;

   VAO m_VAO;
};
