#pragma once
#include <GL/glew.h>
#include <string>
#include <vector>

// 避免与项目中已有的 stb_image 冲突
#define TINYGLTF_NO_STB_IMAGE_WRITE
#define TINYGLTF_NO_INCLUDE_STB_IMAGE
#define TINYGLTF_NO_INCLUDE_JSON

// 提供给 tinygltf 用的 json 和 stb_image
#include "json.hpp"
// stb_image 已在 texture_loader.h 中 define IMPLEMENTATION，这里只需 include
#include "stb_image.h"

#define TINYGLTF_IMPLEMENTATION
#include "tiny_gltf.h"

#include <iostream>

// ---- 数据结构 ----

struct GltfMaterial {
    GLuint baseColorTex     = 0;
    GLuint metallicRoughTex = 0;  // 合并图：G=roughness, B=metallic
    GLuint normalTex        = 0;
    GLuint emissiveTex      = 0;
};

struct GltfMesh {
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;
    int    indexCount    = 0;
    int    materialIndex = -1;
};

struct GltfModel {
    std::vector<GltfMesh>     meshes;
    std::vector<GltfMaterial> materials;
};

// ---- 内部辅助：从文件路径直接上传纹理 ----
static GLuint uploadTextureFromFile(const std::string& path, bool sRGB = false) {
    int w, h, ch;
    stbi_set_flip_vertically_on_load(false);  // glTF 贴图不需要翻转（覆盖 texture_loader 的全局 true）
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &ch, 3); // 强制 RGB 3通道
    if (!data) {
        std::cerr << "[glTF] Failed to load texture: " << path << "\n";
        return 0;
    }
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    // 强制3通道加载，所以 fmt 固定 GL_RGB
    GLenum fmt = GL_RGB;
    GLenum internalFmt = sRGB ? GL_SRGB : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, internalFmt, w, h, 0, fmt, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_image_free(data);
    return id;
}

// ---- 内部辅助：从 tinygltf image 上传纹理 ----
static GLuint uploadGltfTexture(const tinygltf::Model& model, int texIndex, bool sRGB = false) {
    if (texIndex < 0) return 0;
    const auto& tex   = model.textures[texIndex];
    const auto& img   = model.images[tex.source];

    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    GLenum internalFmt = sRGB ? GL_SRGB_ALPHA : GL_RGBA;
    GLenum fmt = GL_RGBA;
    if (img.component == 3) {
        internalFmt = sRGB ? GL_SRGB : GL_RGB;
        fmt = GL_RGB;
    }

    glTexImage2D(GL_TEXTURE_2D, 0, internalFmt, img.width, img.height, 0,
                 fmt, GL_UNSIGNED_BYTE, img.image.data());
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    return id;
}

// ---- 主加载函数 ----
inline GltfModel loadGltf(const std::string& path) {
    // glTF 贴图不需要 Y 翻转（覆盖 texture_loader.h 中 loadTexture 设的全局 flip=true）
    stbi_set_flip_vertically_on_load(false);

    GltfModel result;
    tinygltf::Model    model;
    tinygltf::TinyGLTF loader;
    std::string err, warn;

    bool ok = loader.LoadASCIIFromFile(&model, &err, &warn, path);
    if (!warn.empty()) std::cout << "[glTF warn] " << warn << "\n";
    if (!ok) {
        std::cerr << "[glTF error] " << err << "\n";
        return result;
    }

    // ---- 加载材质贴图 ----
    result.materials.resize(model.materials.size());
    for (int i = 0; i < (int)model.materials.size(); i++) {
        const auto& mat = model.materials[i];
        auto& gm = result.materials[i];

        const auto& pbr = mat.pbrMetallicRoughness;
        gm.baseColorTex     = uploadGltfTexture(model, pbr.baseColorTexture.index, true);
        gm.normalTex        = uploadGltfTexture(model, mat.normalTexture.index, false);
        gm.emissiveTex      = uploadGltfTexture(model, mat.emissiveTexture.index, true);

        // metallicRoughness 合并图：tinygltf 可能把它识别为单通道
        // 用 uploadTextureFromFile 强制以 RGB 加载，确保 G/B 通道可读
        if (pbr.metallicRoughnessTexture.index >= 0) {
            const auto& img = model.images[
                model.textures[pbr.metallicRoughnessTexture.index].source];
            std::string dir = path.substr(0, path.find_last_of("/\\") + 1);
            std::string texPath = dir + img.uri;
            gm.metallicRoughTex = uploadTextureFromFile(texPath, false);
            if (gm.metallicRoughTex == 0) {
                // 回退到 tinygltf 内存数据
                gm.metallicRoughTex = uploadGltfTexture(model, pbr.metallicRoughnessTexture.index, false);
            }
        }
        std::cout << "[glTF] Material[" << i << "] " << mat.name
                  << " metallicRoughTex=" << gm.metallicRoughTex << "\n";
    }

    // ---- 加载 Mesh ----
    // 遍历所有 node，找出带 mesh 的
    std::function<void(int)> processNode = [&](int nodeIdx) {
        const auto& node = model.nodes[nodeIdx];

        if (node.mesh >= 0) {
            const auto& mesh = model.meshes[node.mesh];
            for (const auto& prim : mesh.primitives) {
                if (prim.indices < 0) continue;

                // 读取各 accessor
                auto getAttr = [&](const std::string& name) -> const tinygltf::Accessor* {
                    auto it = prim.attributes.find(name);
                    if (it == prim.attributes.end()) return nullptr;
                    return &model.accessors[it->second];
                };

                const auto* posAcc  = getAttr("POSITION");
                const auto* normAcc = getAttr("NORMAL");
                const auto* tanAcc  = getAttr("TANGENT");
                const auto* uvAcc   = getAttr("TEXCOORD_0");
                if (!posAcc) continue;

                int vertCount = (int)posAcc->count;

                // 构建 interleaved buffer：pos(3) + normal(3) + tangent(4) + uv(2) = 12 floats/vertex
                std::vector<float> verts(vertCount * 12, 0.0f);

                auto fillVec3 = [&](const tinygltf::Accessor* acc, int offset) {
                    if (!acc) return;
                    const auto& bv  = model.bufferViews[acc->bufferView];
                    const auto& buf = model.buffers[bv.buffer];
                    int stride = acc->ByteStride(bv) ? acc->ByteStride(bv) : 12;
                    const uint8_t* src = buf.data.data() + bv.byteOffset + acc->byteOffset;
                    for (int v = 0; v < vertCount; v++) {
                        const float* f = reinterpret_cast<const float*>(src + v * stride);
                        verts[v * 12 + offset + 0] = f[0];
                        verts[v * 12 + offset + 1] = f[1];
                        verts[v * 12 + offset + 2] = f[2];
                    }
                };

                auto fillVec4 = [&](const tinygltf::Accessor* acc, int offset) {
                    if (!acc) return;
                    const auto& bv  = model.bufferViews[acc->bufferView];
                    const auto& buf = model.buffers[bv.buffer];
                    int stride = acc->ByteStride(bv) ? acc->ByteStride(bv) : 16;
                    const uint8_t* src = buf.data.data() + bv.byteOffset + acc->byteOffset;
                    for (int v = 0; v < vertCount; v++) {
                        const float* f = reinterpret_cast<const float*>(src + v * stride);
                        verts[v * 12 + offset + 0] = f[0];
                        verts[v * 12 + offset + 1] = f[1];
                        verts[v * 12 + offset + 2] = f[2];
                        verts[v * 12 + offset + 3] = f[3];
                    }
                };

                auto fillVec2 = [&](const tinygltf::Accessor* acc, int offset) {
                    if (!acc) return;
                    const auto& bv  = model.bufferViews[acc->bufferView];
                    const auto& buf = model.buffers[bv.buffer];
                    int stride = acc->ByteStride(bv) ? acc->ByteStride(bv) : 8;
                    const uint8_t* src = buf.data.data() + bv.byteOffset + acc->byteOffset;
                    for (int v = 0; v < vertCount; v++) {
                        const float* f = reinterpret_cast<const float*>(src + v * stride);
                        verts[v * 12 + offset + 0] = f[0];
                        verts[v * 12 + offset + 1] = f[1];
                    }
                };

                fillVec3(posAcc,  0);   // layout location 0: pos   offset 0
                fillVec3(normAcc, 3);   // layout location 1: normal offset 3
                fillVec4(tanAcc,  6);   // layout location 2: tangent offset 6 (vec4, w=handedness)
                fillVec2(uvAcc,   10);  // layout location 3: uv     offset 10

                // 读取 indices
                const auto& idxAcc = model.accessors[prim.indices];
                const auto& idxBv  = model.bufferViews[idxAcc.bufferView];
                const auto& idxBuf = model.buffers[idxBv.buffer];
                const uint8_t* idxSrc = idxBuf.data.data() + idxBv.byteOffset + idxAcc.byteOffset;
                int idxCount = (int)idxAcc.count;
                std::vector<uint32_t> indices(idxCount);

                if (idxAcc.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_SHORT) {
                    const uint16_t* s = reinterpret_cast<const uint16_t*>(idxSrc);
                    for (int j = 0; j < idxCount; j++) indices[j] = s[j];
                } else if (idxAcc.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_INT) {
                    const uint32_t* s = reinterpret_cast<const uint32_t*>(idxSrc);
                    for (int j = 0; j < idxCount; j++) indices[j] = s[j];
                } else if (idxAcc.componentType == TINYGLTF_COMPONENT_TYPE_UNSIGNED_BYTE) {
                    const uint8_t* s = reinterpret_cast<const uint8_t*>(idxSrc);
                    for (int j = 0; j < idxCount; j++) indices[j] = s[j];
                }

                // 上传 GPU
                GltfMesh gm;
                glGenVertexArrays(1, &gm.VAO);
                glGenBuffers(1, &gm.VBO);
                glGenBuffers(1, &gm.EBO);

                glBindVertexArray(gm.VAO);
                glBindBuffer(GL_ARRAY_BUFFER, gm.VBO);
                glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);

                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gm.EBO);
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t), indices.data(), GL_STATIC_DRAW);

                int stride = 12 * sizeof(float);
                // location 0: position (vec3)
                glEnableVertexAttribArray(0);
                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)(0));
                // location 1: normal (vec3)
                glEnableVertexAttribArray(1);
                glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
                // location 2: tangent (vec4)
                glEnableVertexAttribArray(2);
                glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
                // location 3: texcoord (vec2)
                glEnableVertexAttribArray(3);
                glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(10 * sizeof(float)));

                glBindVertexArray(0);

                gm.indexCount    = idxCount;
                gm.materialIndex = prim.material;
                result.meshes.push_back(gm);
            }
        }

        for (int child : node.children)
            processNode(child);
    };

    // 从默认场景的根节点开始
    int sceneIdx = model.defaultScene >= 0 ? model.defaultScene : 0;
    if (sceneIdx < (int)model.scenes.size()) {
        for (int rootNode : model.scenes[sceneIdx].nodes)
            processNode(rootNode);
    }

    std::cout << "[glTF] Loaded " << result.meshes.size() << " meshes, "
              << result.materials.size() << " materials\n";
    return result;
}
