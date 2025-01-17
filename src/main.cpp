
#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string.h>
#include <fstream>

#include "scene.h"
#include "object.h"
#include "loadobject.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/rotate_vector.hpp>

using namespace std;

bool ortho_per = true;
GLint width = 800, height = 800;

int worldx = 0, worldy = 0, worldz = 0;
int modelx = 0, modely = 0, modelz = 0;
float cam_tgx = 0;
float cam_tgy = 0;
float cam_tgz = 0;
float camerax = 0.0, cameray = 2.0, cameraz = -5.0;
float pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
bool do_move = false;
bool re = false;
float camera_cooldown = 1;
float turb_rotate = 0.f;
float flap_v = 0.f;
float flap_h = 0.f;

bool l_pressed = false;


enum land_state
{
    on_air = 0,
    landed = 1,

};

int landing_state = 0;


static void error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    turb_rotate = 0.f;
    flap_v = 0.f;
    flap_h = 0.f;
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    if (key == GLFW_KEY_P && action == GLFW_PRESS)
        ortho_per = true;
    if (key == GLFW_KEY_O && action == GLFW_PRESS)
        ortho_per = false;
    if (action == GLFW_REPEAT || action == GLFW_PRESS) {
        switch (key)
        {

        case GLFW_KEY_A:
            if (mods == GLFW_MOD_SHIFT) {
                cameraz = cameraz + 0.1;
            }
            else {
                cameraz = cameraz - 0.1;
            }
            break;

        case GLFW_KEY_L:
            if (l_pressed == false)
            {
                l_pressed = true;
            }
            break;

        case GLFW_KEY_LEFT:
            worldy = (worldy + 1) % 360;
            flap_v = -1.f;
            break;

        case GLFW_KEY_RIGHT:
            worldy = (worldy - 1) % 360;
            flap_v = 1.f;
            break;

        case GLFW_KEY_UP:
            do_move = true;
            turb_rotate = 45.f;
            break;

        case GLFW_KEY_DOWN:
            do_move = true;
            re = true;
            turb_rotate = -45.f;
            break;

        case GLFW_KEY_W:
            worldx = (worldx + 1) % 360;
            flap_h = -1.f;
            break;

        case GLFW_KEY_S:
            worldx = (worldx - 1) % 360;
            flap_h = 1.f;
            break;

        default:
            break;

        }
    }
}


void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        //color[(int)(xpos/(width/4))][3 - (int)(ypos/(height/4))] = !(color[(int)(xpos/(width/4))][3 - (int)(ypos/(height/4))]);

    }

}

int main(void)
{
    GLFWwindow* window;
    glfwSetErrorCallback(error_callback);
    if (!glfwInit())
        exit(EXIT_FAILURE);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    window = glfwCreateWindow(width, height, "Simple example", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    scene my_scene;

    // map
    object* sky = read_obj_file("../models/esfera_sm.obj");
    sky->load_texture2D_simple_bmp("../models/sphere_small.bmp", 138, 1000, 500);
    sky->set_light_affects(false);

    my_scene.push_back_object(sky);

    vector<object*> plane;
    vector<glm::vec3> rel_pos;

    // Loading plane parts and textures
    // Body
    plane.push_back(read_obj_file("../models/plane/plane_body.obj"));
    plane[0]->load_texture2D_simple_bmp("../models/plane/plane_body.bmp", 138, 256, 256);
    rel_pos.push_back(glm::vec3(0.f, 0.f, 0.f));
    glm::mat4 plane_scale = glm::scale(glm::mat4(1.0), glm::vec3(0.15, 0.15, 0.15));
    // Back flap
    plane.push_back(read_obj_file("../models/plane/plane_back_flap.obj"));
    plane[1]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
    rel_pos.push_back(glm::vec3(0.f, 3.8f, -5.13f));
    // Left flap
    plane.push_back(read_obj_file("../models/plane/plane_left_flap.obj"));
    plane[2]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
    rel_pos.push_back(glm::vec3(4.f, 0.73f, -0.76f));
    // Right flap
    plane.push_back(read_obj_file("../models/plane/plane_right_flap.obj"));
    plane[3]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
    rel_pos.push_back(glm::vec3(-4.f, 0.73f, -0.76f));
    // Left turb
    plane.push_back(read_obj_file("../models/plane/plane_left_turb.obj"));
    plane[4]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
    rel_pos.push_back(glm::vec3(7.11f, 1.13f, 0.08f));
    // Right turb
    plane.push_back(read_obj_file("../models/plane/plane_right_turb.obj"));
    plane[5]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
    rel_pos.push_back(glm::vec3(-7.11f, 1.13f, 0.08f));
    // Left hex
    plane.push_back(read_obj_file("../models/plane/plane_left_hex.obj"));
    plane[6]->load_texture2D_simple_bmp("../models/grama.bmp", 122, 256, 256);
    rel_pos.push_back(glm::vec3(0.f, 0.84f, 0.f));
    // Right hex
    plane.push_back(read_obj_file("../models/plane/plane_right_hex.obj"));
    plane[7]->load_texture2D_simple_bmp("../models/grama.bmp", 122, 256, 256);
    rel_pos.push_back(glm::vec3(0.f, 0.84f, 0.f));
    // Vertical flap
    plane.push_back(read_obj_file("../models/plane/flap_v.obj"));
    plane[8]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
    rel_pos.push_back(glm::vec3(0.f, 2.4f, -4.08f));

    my_scene.push_back_objects(plane);

    glm::mat4 sky_scale = glm::scale(glm::mat4(1.0), glm::vec3(500, 500, 500));
    sky->Model(sky_scale);

    object* ground = read_obj_file("../models/cubo.obj");
    my_scene.push_back_object(ground);

    ground->load_texture2D_simple_bmp("../models/grama.bmp", 122, 256, 256);

    glm::mat4 ground_transf = glm::scale(glm::translate(glm::mat4(1.0), glm::vec3(0, -99, 0)), glm::vec3(50, 50, 50));
    ground->Model(ground_transf);

    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glViewport(0, 0, width, height);


    float rotation_hex = 0.0;


    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        if (ortho_per) {
            my_scene.perspective(0.75, 1.0, 0.1, 600.0);
        }
        else {
            my_scene.Ortho3D(-2.0, 2.0, -2.0, 2.0, 0.0, 600.0);
        }


        glm::vec3 move_vec = glm::vec3(0);
        bool cm_tg_move = false;
        if (do_move)
        {
            cm_tg_move = true;
            do_move = false;
            move_vec = glm::vec3(plane[0]->get_Model_matrix()[2]);
        }


        glm::vec4 global_direction = glm::vec4(move_vec, 0.0);


        if (re)
        {
            re = false;
            global_direction = global_direction * -1.0f;
        }

        float old_pos_x = pos_x;
        float old_pos_y = pos_y;
        float old_pos_z = pos_z;

        pos_x += global_direction[0];
        pos_y += global_direction[1];
        pos_z += global_direction[2];



        if (l_pressed == true)
        {
            if (landing_state == land_state::on_air)
            {
                pos_y -= 0.1;

                if (pos_y <= -40)
                {
                    l_pressed = false;
                    landing_state = land_state::landed;
                }
            }

            if (landing_state == land_state::landed)
            {
                pos_y += 0.1;

                if (pos_y >= 0)
                {
                    l_pressed = false;
                    landing_state = land_state::on_air;
                }
            }
        }



        glm::mat4 matrix_now = glm::translate(glm::mat4(1.0), glm::vec3(pos_x, pos_y, pos_z));
        matrix_now = glm::rotate(glm::rotate(glm::rotate(matrix_now, glm::radians((float)worldx), glm::vec3(1.0, 0.0, 0.0)), glm::radians((float)worldy), glm::vec3(0.0, 1.0, 0.0)), glm::radians((float)worldz), glm::vec3(0.0, 0.0, 1.0));
        matrix_now = glm::rotate(glm::rotate(glm::rotate(matrix_now, glm::radians((float)modelx), glm::vec3(1.0, 0.0, 0.0)), glm::radians((float)modely), glm::vec3(0.0, 1.0, 0.0)), glm::radians((float)modelz), glm::vec3(0.0, 0.0, 1.0));


        glm::vec3 cam_vec = glm::vec3(camerax, cameray, cameraz);

        // && move_vec == glm::vec3(0)
       

        if (cm_tg_move == false)
        {
            if (camera_cooldown > 0)
            {
                camera_cooldown--;

            }

            else {
                //std::cout << "No move" << std::endl;

                float div = 20;

                cam_tgx += (pos_x - cam_tgx) / div;
                cam_tgy += (pos_y - cam_tgy) / div;
                cam_tgz += (pos_z - cam_tgz) / div;

            }
           
        }
        else
        {
            std::cout << "Move" << std::endl;

            float modz = (pos_z - cam_tgz) / abs(pos_z-cam_tgz);


            if (pos_x >= cam_tgx)
            {
                cam_tgx = std::max(cam_tgx, pos_x - 2);
            }
            else {
                cam_tgx = std::min(cam_tgx, pos_x + 2);
            }

            
            cam_tgy = std::max(cam_tgy, pos_y - 2);

            if (pos_z >= cam_tgz)
            {
                cam_tgz = std::max(cam_tgz, pos_z - 2);
            }
            else {
                cam_tgz = std::min(cam_tgz, pos_z + 2);
            }
            
            camera_cooldown = 20;
        }


        glm::vec3 cam_tg_vec = glm::vec3(cam_tgx,cam_tgy,cam_tgz);


        //cam_tg_vec=  glm::rotate(glm::rotate(glm::rotate(cam_tg_vec, glm::radians((float)worldx), glm::vec3(1.0, 0.0, 0.0)), glm::radians((float)worldy), glm::vec3(0.0, 1.0, 0.0)), glm::radians((float)worldz), glm::vec3(0.0, 0.0, 1.0));
        
        

        cam_vec = glm::rotate(glm::rotate(glm::rotate(cam_vec, glm::radians((float)worldx), glm::vec3(1.0, 0.0, 0.0)), glm::radians((float)worldy), glm::vec3(0.0, 1.0, 0.0)), glm::radians((float)worldz), glm::vec3(0.0, 0.0, 1.0));

        glm::mat4 back_matrix = glm::translate(glm::mat4(1.0), glm::vec3(pos_x, pos_y, pos_z));

        //my_scene.LookAt(cam_vec[0] + pos_x, cam_vec[1] + pos_y, cam_vec[2] + pos_z, pos_x, pos_y, pos_z, 0.0, 1.0, 0.0);
        //my_scene.LookAt(cam_vec[0] + cam_tgx, cam_vec[1] + cam_tgy, cam_vec[2] + cam_tgz, cam_tgx, cam_tgy, cam_tgz, 0.0, 1.0, 0.0);
        my_scene.LookAt(cam_tg_vec[0] + cam_vec[0], cam_tg_vec[1] + cam_vec[1], cam_tg_vec[2] + cam_vec[2], cam_tg_vec[0], cam_tg_vec[1], cam_tg_vec[2], 0.0, 1.0, 0.0);


        // Transformations
        plane[0]->Model(matrix_now * plane_scale);

        /* Flaps */
        for (int i = 1; i < 4; i++) {
            glm::mat4 flap_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[i]);
            glm::mat4 flap_rotation = glm::rotate(glm::mat4(1.f), glm::radians(flap_h * 45.f), glm::vec3(1.f, 0.f, 0.f));
            glm::mat4 flap_to_pos = glm::translate(glm::mat4(1.f), rel_pos[i]);
            plane[i]->Model(matrix_now * plane_scale * flap_to_pos * flap_rotation * flap_to_origin);
        }

        /* Turb */
        // Left
        glm::mat4 lturb_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[4]);
        glm::mat4 lturb_rotation = glm::rotate(glm::mat4(1.f), glm::radians(turb_rotate), glm::vec3(1.f, 0.f, 0.f));
        glm::mat4 lturb_to_pos = glm::translate(glm::mat4(1.f), rel_pos[4]);
        plane[4]->Model(matrix_now * plane_scale * lturb_to_pos * lturb_rotation * lturb_to_origin);

        // Right
        glm::mat4 rturb_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[5]);
        glm::mat4 rturb_rotation = glm::rotate(glm::mat4(1.f), glm::radians(turb_rotate), glm::vec3(1.f, 0.f, 0.f));
        glm::mat4 rturb_to_pos = glm::translate(glm::mat4(1.f), rel_pos[5]);
        plane[5]->Model(matrix_now * plane_scale * rturb_to_pos * rturb_rotation * rturb_to_origin);

        /* Helix */
        // Left hex
        glm::mat4 lhex_to_origin = glm::translate(glm::mat4(1.f), -(rel_pos[4] + rel_pos[6]));
        glm::mat4 lhex_rotation = glm::rotate(glm::mat4(1.f), glm::radians(rotation_hex), glm::vec3(0.f, 1.f, 0.f));
        glm::mat4 lhex_to_rel_pos = glm::translate(glm::mat4(1.f), rel_pos[6]);
        plane[6]->Model(matrix_now * plane_scale * lturb_to_pos * lturb_rotation * lhex_to_rel_pos * lhex_rotation * lhex_to_origin);
        // Right hex
        glm::mat4 rhex_to_origin = glm::translate(glm::mat4(1.f), -(rel_pos[5] + rel_pos[7]));
        glm::mat4 rhex_rotation = glm::rotate(glm::mat4(1.f), glm::radians(-rotation_hex), glm::vec3(0.f, 1.f, 0.f));
        glm::mat4 rhex_to_rel_pos = glm::translate(glm::mat4(1.f), rel_pos[7]);
        plane[7]->Model(matrix_now * plane_scale * rturb_to_pos * rturb_rotation * rhex_to_rel_pos * rhex_rotation * rhex_to_origin);

        /* Vertical flap */
        glm::mat4 flapv_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[8]);
        glm::mat4 flapv_rotation = glm::rotate(glm::mat4(1.f), glm::radians(flap_v * 45.f), glm::vec3(0.f, 1.f, 0.f));
        glm::mat4 flapv_to_pos = glm::translate(glm::mat4(1.f), rel_pos[8]);
        plane[8]->Model(matrix_now * plane_scale * flapv_to_pos * flapv_rotation * flapv_to_origin);


        if (rotation_hex < 360.f)
            rotation_hex += 0.15f;
        else
            rotation_hex = 0;

        my_scene.render();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);

    glfwTerminate();
    exit(EXIT_SUCCESS);
}
