#ifndef _SPACE_SHADER_HH_
#define _SPACE_SHADER_HH_

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

namespace space {

class shader {
  public:
    unsigned int ID;
    shader() {}

    void init(const char* vertex_path, const char* fragment_path);
    void use();
    void set_float(const std::string& name, float value) const;
    void set_mat4(const std::string& name, const glm::mat4& mat) const;
    void set_vec3(const std::string& name, const glm::vec3& value) const;
    void set_vec3(const std::string& name, float x, float y, float z) const;
};

}

#endif
