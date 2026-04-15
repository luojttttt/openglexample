#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>

struct ObjMesh {
    std::vector<float> vertices;  // pos(3) + normal(3) + uv(2) = 8 floats per vertex
    int vertexCount;
};

// 简单的 OBJ 加载器（支持 v, vn, vt, f）
inline ObjMesh loadOBJ(const std::string& path) {
    ObjMesh mesh;

    std::vector<float> tempPositions;
    std::vector<float> tempNormals;
    std::vector<float> tempTexCoords;

    // OBJ 索引是 1-based
    // 我们需要把 pos/uv/normal 索引组合展开为顶点
    struct FaceVertex {
        int posIdx, uvIdx, normalIdx;
        bool operator<(const FaceVertex& o) const {
            if (posIdx != o.posIdx) return posIdx < o.posIdx;
            if (uvIdx != o.uvIdx) return uvIdx < o.uvIdx;
            return normalIdx < o.normalIdx;
        }
    };

    std::map<FaceVertex, int> vertexMap;
    std::vector<float> expandedVertices;

    // 尝试多个路径
    std::vector<std::string> paths = { path, "../../" + path, "../" + path };
    std::ifstream file;
    for (const auto& p : paths) {
        file.open(p);
        if (file.is_open()) {
            std::cout << "[OBJ] Loaded: " << p << std::endl;
            break;
        }
    }

    if (!file.is_open()) {
        std::cerr << "[OBJ] FAILED to load: " << path << std::endl;
        mesh.vertexCount = 0;
        return mesh;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v") {
            float x, y, z;
            iss >> x >> y >> z;
            tempPositions.push_back(x);
            tempPositions.push_back(y);
            tempPositions.push_back(z);
        } else if (prefix == "vn") {
            float x, y, z;
            iss >> x >> y >> z;
            tempNormals.push_back(x);
            tempNormals.push_back(y);
            tempNormals.push_back(z);
        } else if (prefix == "vt") {
            float u, v;
            iss >> u >> v;
            tempTexCoords.push_back(u);
            tempTexCoords.push_back(v);
        } else if (prefix == "f") {
            // 解析面：支持 v, v/vt, v/vt/vn, v//vn 格式
            std::vector<FaceVertex> faceVerts;
            std::string vertexStr;
            while (iss >> vertexStr) {
                FaceVertex fv = {0, 0, 0};

                // 替换 / 为空格方便解析
                std::string s = vertexStr;
                for (char& c : s) if (c == '/') c = ' ';

                std::istringstream viss(s);
                viss >> fv.posIdx;
                if (viss >> fv.uvIdx) {
                    // 有 UV
                } else {
                    fv.uvIdx = 0;
                }
                if (!(viss >> fv.normalIdx)) {
                    fv.normalIdx = 0;
                }

                // OBJ 索引是 1-based，负数表示相对索引
                if (fv.posIdx > 0) fv.posIdx--;
                else if (fv.posIdx < 0) fv.posIdx = (int)(tempPositions.size() / 3) + fv.posIdx;

                if (fv.uvIdx > 0) fv.uvIdx--;
                else if (fv.uvIdx < 0) fv.uvIdx = (int)(tempTexCoords.size() / 2) + fv.uvIdx;

                if (fv.normalIdx > 0) fv.normalIdx--;
                else if (fv.normalIdx < 0) fv.normalIdx = (int)(tempNormals.size() / 3) + fv.normalIdx;

                faceVerts.push_back(fv);
            }

            // 三角化（fan triangulation）
            for (size_t i = 1; i + 1 < faceVerts.size(); i++) {
                FaceVertex tri[3] = { faceVerts[0], faceVerts[i], faceVerts[i + 1] };
                for (int j = 0; j < 3; j++) {
                    const FaceVertex& fv = tri[j];

                    // 检查是否已有此顶点
                    auto it = vertexMap.find(fv);
                    if (it != vertexMap.end()) {
                        // 已存在，复用
                        int idx = it->second;
                        mesh.vertices.insert(mesh.vertices.end(),
                            expandedVertices.begin() + idx * 8,
                            expandedVertices.begin() + (idx + 1) * 8);
                    } else {
                        // 新顶点
                        float vx = 0, vy = 0, vz = 0;
                        float nx = 0, ny = 0, nz = 0;
                        float tu = 0, tv = 0;

                        if (fv.posIdx >= 0 && fv.posIdx * 3 + 2 < (int)tempPositions.size()) {
                            vx = tempPositions[fv.posIdx * 3];
                            vy = tempPositions[fv.posIdx * 3 + 1];
                            vz = tempPositions[fv.posIdx * 3 + 2];
                        }
                        if (fv.normalIdx >= 0 && fv.normalIdx * 3 + 2 < (int)tempNormals.size()) {
                            nx = tempNormals[fv.normalIdx * 3];
                            ny = tempNormals[fv.normalIdx * 3 + 1];
                            nz = tempNormals[fv.normalIdx * 3 + 2];
                        }
                        if (fv.uvIdx >= 0 && fv.uvIdx * 2 + 1 < (int)tempTexCoords.size()) {
                            tu = tempTexCoords[fv.uvIdx * 2];
                            tv = tempTexCoords[fv.uvIdx * 2 + 1];
                        }

                        int newIdx = (int)(expandedVertices.size() / 8);
                        vertexMap[fv] = newIdx;
                        expandedVertices.push_back(vx);
                        expandedVertices.push_back(vy);
                        expandedVertices.push_back(vz);
                        expandedVertices.push_back(nx);
                        expandedVertices.push_back(ny);
                        expandedVertices.push_back(nz);
                        expandedVertices.push_back(tu);
                        expandedVertices.push_back(tv);

                        mesh.vertices.insert(mesh.vertices.end(),
                            expandedVertices.end() - 8, expandedVertices.end());
                    }
                }
            }
        }
    }

    mesh.vertexCount = (int)(mesh.vertices.size() / 8);
    std::cout << "[OBJ] Vertices: " << mesh.vertexCount << std::endl;
    return mesh;
}

#endif
