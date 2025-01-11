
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
#include "glm/gtx/rotate_vector.hpp"
#include <glm/ext.hpp>

#include <glm/gtx/rotate_vector.hpp>


using namespace std;

bool ortho_per = true;
GLint width = 800,height = 800; 

int worldx=0, worldy=0, worldz=0;
int modelx = 0, modely = 0, modelz = 0;
float camerax=0.0,cameray=2.0,cameraz=-5.0;
float pos_x = 0.0, pos_y = 0.0, pos_z = 0.0;
bool do_move = false;
bool re = false;

 
static void error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}
 
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    if ( key == GLFW_KEY_P && action == GLFW_PRESS ) 
        ortho_per = true;
    if ( key == GLFW_KEY_O && action == GLFW_PRESS ) 
       ortho_per = false;
    if(action == GLFW_REPEAT|| action == GLFW_PRESS){
        switch (key)
        {
        case GLFW_KEY_Q:
            if (mods == GLFW_MOD_SHIFT) {
                worldx = (worldx + 5)%360;
            }
            else {
                worldx = (worldx - 5)%360;
            }
            break;
        case GLFW_KEY_W:
            if (mods == GLFW_MOD_SHIFT) {
                worldy = (worldy + 5)%360;
            }
            else {
                worldy = (worldy - 5)%360;
            }
            
        case GLFW_KEY_E:
            if (mods == GLFW_MOD_SHIFT) {
                worldz = (worldz + 5)%360;
            }
            else {
                worldz = (worldz - 5)%360;
            }
            break;
        case GLFW_KEY_A:
            if (mods == GLFW_MOD_SHIFT) {
                cameraz = cameraz + 0.1;
            }
            else {
                cameraz = cameraz - 0.1;
            }
            break;

        case GLFW_KEY_LEFT:
            //pos_y = pos_y + 0.1;
            worldy = (worldy + 1) % 360;
            
            
            //camerax = camerax + 0.1;
           
            break;

        case GLFW_KEY_RIGHT:
            //pos_x = pos_x - 0.1;
            //pos_z = pos_z + 0.1;
            worldy = (worldy - 1) % 360;

            
          
            //camerax = camerax + 0.1;

            break;

        case GLFW_KEY_UP:
            //pos_z = pos_z + 0.1;
            do_move = true;
            //camerax = camerax + 0.1;

            break;

        case GLFW_KEY_DOWN:
            //pos_z = pos_z + 0.1;
            do_move = true;
            re = true;
            //camerax = camerax + 0.1;

            break;

        
        
        default:
            break;
        }


        

    }

}
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS){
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
    vector<object*> braco;

    braco.push_back(read_obj_file("models/aviao2.obj"));
    braco.push_back(read_obj_file("models/cubot.obj"));
    my_scene.push_back_object(braco[0]);
    
    //my_scene.push_back_object(braco[1]);
    braco[1]->set_skybox(true);
    my_scene.skybox_obj = braco[1];
    braco[0]->load_texture2D_simple_bmp("models/grama.bmp", 122, 256, 256);
    braco[1]->load_texture2D_simple_bmp("models/ceu.bmp", 122, 256, 256);

    braco.push_back(read_obj_file("../models/aviao2.obj"));
    braco.push_back(read_obj_file("../models/cubo.obj"));
    my_scene.push_back_object(braco[0]);
    my_scene.push_back_object(braco[1]);
    braco[0]->load_texture2D_simple_bmp("../models/ceu.bmp", 122, 256, 256);
    braco[1]->load_texture2D_simple_bmp("../models/texture.bmp", 138, 1000, 500);

    glm::mat4 left_mod = glm::translate(glm::mat4(1.0), glm::vec3(0, 0, 0));
    glm::mat4 left_scale = glm::scale(glm::mat4(1.0), glm::vec3(20, 20, 20));

    glm::mat4 plane_scale = glm::scale(glm::mat4(1.0), glm::vec3(0.15, 0.15, 0.15));
    braco[1]->push_right_matrix(left_scale);
    
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glViewport(0, 0,width , height);
    
    bool shift_box = false;
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
        if (ortho_per){
           my_scene.perspective(0.75,1.0,0.1,200.0);
        }else{
           my_scene.Ortho3D(-2.0,2.0,-2.0,2.0,0.0,200.0);
        }


        glm::vec3 move_vec = glm::vec3(0);
        if (do_move)
        {
            do_move = false;
            move_vec = glm::vec3(braco[0]->get_Model_matrix()[2]);
            //move_vec[1] = 0;
            //shift_box = true;
            
        }

        //move_vec = glm::rotate(glm::rotate(glm::rotate(move_vec, glm::radians((float)worldx), glm::vec3(1.0, 0.0, 0.0)), glm::radians((float)worldy), glm::vec3(0.0, 1.0, 0.0)), glm::radians((float)worldz), glm::vec3(0.0, 0.0, 1.0));

        glm::vec4 global_direction =   glm::vec4(move_vec, 0.0);


        //global_direction = global_direction * braco[0]->get_Model_matrix();

        if (re)
        {
            re = false;
            global_direction = global_direction * -1.0f;
        }

        pos_x += global_direction[0];
        pos_y += global_direction[1];
        pos_z += global_direction[2];
        glm::mat4 matrix_now = glm::translate(glm::mat4(1.0), glm::vec3(pos_x, pos_y, pos_z));
        matrix_now = glm::rotate(glm::rotate(glm::rotate(matrix_now,glm::radians((float)worldx),glm::vec3(1.0,0.0,0.0)),glm::radians((float)worldy),glm::vec3(0.0,1.0,0.0)),glm::radians((float)worldz),glm::vec3(0.0,0.0,1.0));
        matrix_now = glm::rotate(glm::rotate(glm::rotate(matrix_now, glm::radians((float)modelx), glm::vec3(1.0, 0.0, 0.0)), glm::radians((float)modely), glm::vec3(0.0, 1.0, 0.0)), glm::radians((float)modelz), glm::vec3(0.0, 0.0, 1.0));
        
        
        glm::vec3 cam_vec = glm::vec3(camerax, cameray, cameraz);

        cam_vec = glm::rotate(glm::rotate(glm::rotate(cam_vec, glm::radians((float)worldx), glm::vec3(1.0, 0.0, 0.0)), glm::radians((float)worldy), glm::vec3(0.0, 1.0, 0.0)), glm::radians((float)worldz), glm::vec3(0.0, 0.0, 1.0));

        glm::mat4 back_matrix = glm::translate(glm::mat4(1.0), glm::vec3(pos_x, pos_y, pos_z));

        my_scene.LookAt(cam_vec[0] + pos_x, cam_vec[1] + pos_y, cam_vec[2] + pos_z, pos_x, pos_y, pos_z, 0.0, 1.0, 0.0);

       
        

        
        //glm::mat4 box_disloc = glm::translate(braco[1]->get_Model_matrix(), glm::vec3(pos_x, pos_y, pos_z));
        //braco[1]->push_left_matrix(box_disloc);

       

        braco[0]->Model(matrix_now);
        braco[0]->push_right_matrix(plane_scale);


        
        
        glDepthMask(GL_FALSE);
        /*GLint OldCullFaceMode;
        glGetIntegerv(GL_CULL_FACE_MODE, &OldCullFaceMode);
        GLint OldDepthFuncMode;
        glGetIntegerv(GL_DEPTH_FUNC, &OldDepthFuncMode);
        glCullFace(OldCullFaceMode);
        glDepthFunc(OldDepthFuncMode);
        glCullFace(GL_FRONT);
        glDepthFunc(GL_LEQUAL);*/
        my_scene.render_sky_box();

       
        glDepthMask(GL_TRUE);
        
       
        my_scene.render();              
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
 
    glfwDestroyWindow(window);
 
    glfwTerminate();
    exit(EXIT_SUCCESS);
}
