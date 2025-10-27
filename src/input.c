#include <GLFW/glfw3.h>
#include "transform.h"
#include "input.h"

void handle_input(GLFWwindow *w, Transform *t, float dt)
{
	const float speed = 500.0f;
	float dx = 0.0f;
	float dy = 0.0f;

	if (glfwGetKey(w, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(w, GLFW_TRUE);
    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) dx -= speed * dt;
    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) dx += speed * dt;
    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) dy -= speed * dt;
    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) dy += speed * dt;

    t_translate(t, (vec3){dx, dy, 0.0f});
    t_rebuild(t);
}
