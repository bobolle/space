#include "space_render.hh"

unsigned int width = 1024;
unsigned int height = 768;

void framebuffer_cb(GLFWwindow* window, int w, int h) {
  width = w;
  height = h;
  glViewport(0, 0, w, h);
}

namespace space {

int renderer::init() {
  if (!glfwInit()) {
    return -1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

  window = glfwCreateWindow(1024, 768, "Space", nullptr, nullptr);

  if (!window) {
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);
  glfwSetWindowUserPointer(window, this);
  glfwSetFramebufferSizeCallback(window, framebuffer_cb);

  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    return -1;
  }

  glEnable(GL_DEPTH_TEST);

  space_shader.init("shader/basic.vs", "shader/basic.fs");
  generate_sphere();

  return 0;
}

void renderer::process_input() {
  float space_camera_speed = static_cast<float>(10 * space_camera.delta_time);

  double xpos, ypos;
  glfwGetCursorPos(window, &xpos, &ypos);
  xpos = static_cast<float>(xpos);
  ypos = static_cast<float>(ypos);

  if (space_camera.first_mouse) {
    space_camera.last_x = xpos;
    space_camera.last_y = ypos;
    space_camera.first_mouse = false;
  }

  float xoffset = xpos - space_camera.last_x;
  float yoffset = ypos - space_camera.last_y;

  space_camera.last_x = xpos;
  space_camera.last_y = ypos;

  float sensitivity = 0.1f;
  xoffset *= sensitivity;
  yoffset *= sensitivity;

  space_camera.yaw += xoffset;
  space_camera.pitch -= yoffset;

  if (space_camera.pitch > 89.0f) {
    space_camera.pitch = 89.0f;
  }

  if (space_camera.pitch < -89.0f) {
    space_camera.pitch = -89.0f;
  }

  glm::vec3 front;
  front.x = cos(glm::radians(space_camera.yaw)) * cos(glm::radians(space_camera.pitch));
  front.y = sin(glm::radians(space_camera.pitch));
  front.z = sin(glm::radians(space_camera.yaw)) * cos(glm::radians(space_camera.pitch));

  space_camera.front = glm::normalize(front);

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    space_camera.pos += space_camera_speed * glm::vec3(cos(glm::radians(space_camera.yaw)), 0.0f, sin(glm::radians(space_camera.yaw)));
  }
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    space_camera.pos -= space_camera_speed * glm::vec3(cos(glm::radians(space_camera.yaw)), 0.0f, sin(glm::radians(space_camera.yaw)));
  }
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    space_camera.pos -= glm::normalize(glm::cross(space_camera.front, space_camera.up)) * space_camera_speed;
  }
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    space_camera.pos += glm::normalize(glm::cross(space_camera.front, space_camera.up)) * space_camera_speed;
  }
  if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
    space_camera.pos += space_camera.up * space_camera_speed;
  }
  if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
    space_camera.pos -= space_camera.up * space_camera_speed;
  }
}

void renderer::generate_sphere() {
  mesh mesh;

  float radius = 1.0f;
  std::vector<float> vertices;
  std::vector<unsigned int> indices;

  unsigned int sector_count;
  unsigned int stack_count;

  if (radius < 0.5f) {
    sector_count = 22;
    stack_count  = 10;
  } else {
    sector_count = 36;
    stack_count  = 18;
  }

  for (unsigned int i = 0; i <= stack_count; ++i) {
    float stack_angle = glm::pi<float>() / 2 - i * glm::pi<float>() / stack_count;
    float xy = radius * cosf(stack_angle);
    float z = radius * sinf(stack_angle);

    for (unsigned int j = 0; j <= sector_count; ++j) {
      float sector_angle = j * 2 * glm::pi<float>() / sector_count;
      float x = xy * cosf(sector_angle);
      float y = xy * sinf(sector_angle);

      vertices.push_back(x);
      vertices.push_back(y);
      vertices.push_back(z);

      glm::vec3 normal = glm::normalize(glm::vec3(x, y, z));
      vertices.push_back(normal.x);
      vertices.push_back(normal.y);
      vertices.push_back(normal.z);
    }
  }

  for (unsigned int i = 0; i < stack_count; ++i) {
    unsigned int k1 = i * (sector_count + 1);
    unsigned int k2 = k1 + sector_count + 1;

    for (unsigned int j = 0; j < sector_count; ++j, ++k1, ++k2) {
      if (i != 0) {
        indices.push_back(k1);
        indices.push_back(k2);
        indices.push_back(k1 + 1);
      }

      if (i != (stack_count - 1)) {
        indices.push_back(k1 + 1);
        indices.push_back(k2);
        indices.push_back(k2 + 1);
      }
    }
  }

  mesh.indices_size = static_cast<unsigned int>(indices.size());

  glGenVertexArrays(1, &mesh.VAO);
  glGenBuffers(1, &mesh.VBO);
  glGenBuffers(1, &mesh.EBO);

  glBindVertexArray(mesh.VAO);

  glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  sphere_mesh = mesh;
}

void renderer::calculate_physics(float dt) {
  const float G = 6.67430e-3f;

  for (unsigned int i = 0; i < space_container.size(); ++i) {
    for (unsigned int j = i + 1; j < space_container.size(); ++j) {
      glm::vec3 direction = space_container[j].position - space_container[i].position;
      float distance = glm::length(direction);
      if (distance < 0.001f) continue;

      if (distance < space_container[i].radius + space_container[j].radius) {

      }

      glm::vec3 force_direction = glm::normalize(direction);
      float force = G * (space_container[i].mass * space_container[j].mass) / (distance * distance);
      glm::vec3 acceleration_i = force / space_container[i].mass * force_direction;
      glm::vec3 acceleration_j = -force / space_container[j].mass * force_direction;

      space_container[i].velocity += acceleration_i * dt;
      space_container[j].velocity += acceleration_j * dt;
    }
  }

  for (auto& body : space_container) {
    body.position += body.velocity * dt;
  }
}

void renderer::render() {
  space_shader.use();
  glm::mat4 projection = glm::perspective(glm::radians(space_camera.fov), (float)width / (float)height, 0.1f, 200.0f);
  space_shader.set_mat4("projection", projection);

  //float rock_scale =    pow(body.mass, 1.0f / 3.7f);
  //float star_scale =    pow(body.mass, 0.8f);
  //float gas_scale =     pow(body.mass, 0.2f);
  //float white_scale =   pow(body.mass, -1.0f / 3.0f);
  //float neutron_scale = 0.00002f;
  //float default_scale = pow(body.mass, 1.0f / 3.0f);

  body planet;
  planet.type = body_type::ROCK;
  planet.color = {0.05f, 0.09f, 0.12f};
  planet.position = {50.0f, 0.0f, 0.0f};
  planet.velocity = {0.0f, 0.0f, 0.5f};
  planet.mass = 300.0f;
  planet.radius = pow(planet.mass, 1.0f / 3.7f);

  body tiny;
  tiny.type = body_type::ROCK;
  tiny.color = {0.35f, 0.20f, 0.08f};
  tiny.position = {30.0f, 0.0f, 2.0f};
  tiny.velocity = {-0.1f, 0.0f, 0.05f};
  tiny.mass = 10.0f;
  tiny.radius = pow(tiny.mass, 1.0f / 3.7f);

  body blue;
  blue.type = body_type::GAS;
  blue.color = {0.35f, 0.48f, 0.58f};
  blue.position = {-18.0f, 2.0f, 0.0f};
  blue.velocity = {5.0f, 0.0f, -0.6f};
  blue.mass = 30.0f;
  blue.radius = pow(blue.mass, 1.0f / 3.7f);

  body death;
  death.type = body_type::STAR;
  death.color = {0.45f, 0.19f, 0.12f};
  death.position = {0.0f, 0.0f, 0.0f};
  death.velocity = {0.0f, 0.0f, 0.0f};
  death.mass = 2000.0f;
  death.radius = pow(death.mass, 1.0f / 3.7f);

  space_container.push_back(planet);
  space_container.push_back(tiny);
  space_container.push_back(blue);
  space_container.push_back(death);


  while (!glfwWindowShouldClose(window)) {
    float current_frame = static_cast<float>(glfwGetTime());
    space_camera.delta_time = current_frame - space_camera.last_frame;
    space_camera.last_frame = current_frame;

    process_input();

    calculate_physics(space_camera.delta_time);

    glClearColor(0.00f, 0.00f, 0.00f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    space_shader.use();

    glm::mat4 projection = glm::perspective(glm::radians(space_camera.fov), (float)width / (float)height, 0.1f, 200.0f);
    space_shader.set_mat4("projection", projection);

    glm::mat4 view = glm::lookAt(space_camera.pos, space_camera.pos + space_camera.front, space_camera.up);
    space_shader.set_mat4("view", view);

    for (auto& body : space_container) {
      space_shader.set_vec3("objectColor", body.color);
      space_shader.set_vec3("lightColor", 1.0f, 1.0f, 1.0f);
      space_shader.set_vec3("lightPos", (death.position + glm::vec3(0.0f, 15.0f, 0.0f)));
      space_shader.set_vec3("viewPos", space_camera.pos);

      glm::mat4 model = glm::translate(glm::mat4(1.0f), body.position);

      model = glm::scale(model, glm::vec3(body.radius));

      space_shader.set_mat4("model", model);

      glBindVertexArray(sphere_mesh.VAO);
      glDrawElements(GL_TRIANGLES, sphere_mesh.indices_size, GL_UNSIGNED_INT, 0);
    }

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  for (auto& body : space_container) {
    glDeleteVertexArrays(1, &sphere_mesh.VAO);
    glDeleteBuffers(1, &sphere_mesh.VBO);
    glDeleteBuffers(1, &sphere_mesh.EBO);
  }

  glfwDestroyWindow(window);
  glfwTerminate();
}

}
