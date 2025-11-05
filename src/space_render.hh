#ifndef _SPACE_RENDERING_HH_
#define _SPACE_RENDERING_HH_

#include "space_shader.hh"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <cmath>

namespace space {

struct camera {
  glm::vec3 pos = glm::vec3(0.0f, 0.0f, 20.0f);
  glm::vec3 front = glm::vec3(0.0f, 0.0f, 0.0f);
  glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

  float delta_time = 0.0f;
  float last_frame = 0.0f;

  bool first_mouse = true;
  float yaw = -90.0f;
  float pitch = 0.0f;
  float last_x = 800.0f / 2.0;
  float last_y = 600.0f / 2.0;
  float fov = 60.0f;
};

struct mesh {
  unsigned int VBO, VAO, EBO;
  unsigned int indices_size;
};

struct color {
  float r;
  float g;
  float b;
};

enum class body_type {
  ROCK,
  GAS,
  STAR,
  NEUTRON,
  WHITE_D
};

struct body {
  body_type type;
  glm::vec3 color;
  glm::vec3 position;
  glm::vec3 velocity;
  float mass;
  float radius;
};

class renderer {
  private:
    GLFWwindow* window;
    shader space_shader;
    camera space_camera;
    std::vector<body> space_container;

    mesh sphere_mesh;

  public:
    renderer() {}
    int init();
    void process_input();
    void generate_sphere_mesh();
    void calculate_physics(float dt);
    void render();
};

}

#endif
