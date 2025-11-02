#ifndef _SPACE_SHADER_HH_
#define _SPACE_SHADER_HH_

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

namespace space {

class Shader {
  public:
    unsigned int ID;
    Shader() {}

    void init(const char* vertex_path, const char* fragment_path);
    void use();
    void set_float(const std::string& name, bool value) const;
    void set_mat4(const std::string& name, glm::mat4& mat) const;
};

}

#endif
