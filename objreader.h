#ifndef OBJ_READER_H
#define OBJ_READER_H

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Basic structures to hold data
struct Vertex {
  float x, y, z;
};

struct Face {
  std::vector<int> vIndices;
};

struct Vec3 {
  float x, y, z;
};

class Model {
public:
  std::vector<Vec3> verts;
  std::vector<std::vector<int>> faces;
  Model(const std::string &filename) {
    std::ifstream in;
    in.open(filename, std::ifstream::in);

    if (in.fail()) {
      std::cerr << "Failed to open file: " << filename << std::endl;
      return;
    }

    std::string line;
    while (!in.eof()) {
      std::getline(in, line);
      std::istringstream iss(line.c_str());
      char trash;

      if (!line.compare(0, 2, "v ")) {
        iss >> trash;
        Vec3 v;
        iss >> v.x >> v.y >> v.z;
        verts.push_back(v);
      } else if (!line.compare(0, 2, "f ")) {
        std::vector<int> f;
        std::string segment;
        iss >> trash;
        while (iss >> segment) {
          size_t slashPos = segment.find('/');
          std::string indexStr = (slashPos != std::string::npos)
                                     ? segment.substr(0, slashPos)
                                     : segment;

          f.push_back(std::stoi(indexStr) - 1);
        }
        faces.push_back(f);
      }
    }
    std::cout << "Model loaded: " << verts.size() << " verts, " << faces.size()
              << " faces." << std::endl;
  }
};

#endif
