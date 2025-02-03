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

using namespace std;

bool ortho_per = true;
GLint width = 800,height = 800; 

float worldx=0.0, worldy=0.0, worldz=0.0;
float camerax=0.0,cameray=2.0,cameraz=-5.0;
float posx=0.0, posy=5.0, posz=0.0;
float move_dir=0.0;
float turb_rotate = 0.f;
float flap_v = 0.f;
float flap_h = 0.f;

bool landing_takeoff = false;
bool on_land = false;

void set_light_default(LightProperties &light){
   light.is_camera_coordinate = true;
   light.isEnabled = true;
   light.isLocal = true;
   light.isSpot = false;

   light.ambient[0] = light.ambient[1] = light.ambient[2] = 0.3;
   light.color[0] = light.color[1] = light.color[2] = 1.0;
   light.position[0] =  0.0;
   light.position[1] = 5.0;
   light.position[2] = 0.0;
   
   light.constantAttenuation = 1.0;
   light.linearAttenuation = 0.0;
   light.quadraticAttenuation = 0.0;
   return;
}

 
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
    if ( key == GLFW_KEY_L && action == GLFW_PRESS ) {
        landing_takeoff = true;
        move_dir = 0.0;
        turb_rotate = 0.0;
        flap_h = 0.0;
        flap_v = 0.0;
    }
    
    if(action == GLFW_PRESS && !landing_takeoff && !on_land){
        switch (key)
        {

            // case GLFW_KEY_Q:
            //     if (mods == GLFW_MOD_SHIFT) {
            //         worldx = (worldx + 5)%360;
            //     }
            //     else {
            //         worldx = (worldx - 5)%360;
            //     }
            //     break;

            // case GLFW_KEY_W:
            //     if (mods == GLFW_MOD_SHIFT) {
            //         worldy = (worldy + 5)%360;
            //     }
            //     else {
            //         worldy = (worldy - 5)%360;
            //     }
            //     break;

            // case GLFW_KEY_E:
            //     if (mods == GLFW_MOD_SHIFT) {
            //         worldz = (worldz + 5)%360;
            //     }
            //     else {
            //         worldz = (worldz - 5)%360;
            //     }
            //     break;

            case GLFW_KEY_A:
                if (mods == GLFW_MOD_SHIFT) {
                    cameraz = cameraz + 0.1;
                }
                else {
                    cameraz = cameraz - 0.1;
                }
                break;

            // Forward and backward
            case GLFW_KEY_UP:
                move_dir += 1.0;
                if(move_dir>1.0) move_dir = 1.0;
                turb_rotate += 45.0;
                if(turb_rotate > 45.0) turb_rotate = 45.0;
                break;

            case GLFW_KEY_DOWN:
                move_dir -= 1.0;
                if(move_dir<-1.0) move_dir = -1.0;
                turb_rotate -= 45.0;
                if(turb_rotate < -45.0) turb_rotate = -45.0;
                break;

            // Left and right
            case GLFW_KEY_LEFT:
                flap_v -= 1.f;
                if(flap_v < -1.f) flap_v = -1.f;
                break;

            case GLFW_KEY_RIGHT:
                flap_v += 1.f;
                if(flap_v > 1.f) flap_v = 1.f;
                break;

            // Up and down
            case GLFW_KEY_W:
                flap_h -= 1.f;
                if(flap_h < -1.f) flap_h = -1.f;
                break;

            case GLFW_KEY_S:
                flap_h += 1.f;
                if(flap_h > 1.f) flap_h = 1.f;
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
    
    LightProperties light0,light1;
    set_light_default(light0);
    light0.position[0] = 50.0;
    light0.position[1] = 100.0;

    
    my_scene.set_light(0, light0);

    my_scene.set_shadow_light_0(0.30, 10.0, 200.0, 0.0, 0.0, 0.0);

    // map
    object* sky = read_obj_file("../models/esfera_sm.obj");
    sky->load_texture2D_simple_bmp("../models/sphere_small.bmp", 138, 1000, 500);
    sky->set_texture_combiner(1);
    sky->Model(glm::scale(glm::mat4(1.0), glm::vec3(500, 500, 500)));

    my_scene.push_back_object(sky);

    vector<object*> plane;
    vector<glm::vec3> rel_pos;

    bool complex = true;

    string plane_dir = "../models/plane/";
    if(complex) plane_dir = "../models/complex_plane/";

    // Loading plane parts and textures
    glm::mat4 plane_scale = glm::scale(glm::mat4(1.0), glm::vec3(0.15, 0.15, 0.15));
    // Body
    plane.push_back(read_obj_file(plane_dir+"plane_body.obj"));
    plane[0]->set_texture_combiner(2);
    
    // Back flap
    plane.push_back(read_obj_file(plane_dir+"plane_back_flap.obj"));
    plane[1]->set_texture_combiner(2);
    
    // Left flap
    plane.push_back(read_obj_file(plane_dir+"plane_left_flap.obj"));
    plane[2]->set_texture_combiner(2);
    
    // Right flap
    plane.push_back(read_obj_file(plane_dir+"plane_right_flap.obj"));
    plane[3]->set_texture_combiner(2);
    
    // Left turb
    plane.push_back(read_obj_file(plane_dir+"plane_left_turb.obj"));
    plane[4]->set_texture_combiner(2);
    
    // Right turb
    plane.push_back(read_obj_file(plane_dir+"plane_right_turb.obj"));
    plane[5]->set_texture_combiner(2);
    
    // Left hex
    plane.push_back(read_obj_file(plane_dir+"plane_left_hex.obj"));
    plane[6]->set_color(0.0, 0.0, 0.0);
    plane[6]->set_texture_combiner(0);
    
    // Right hex
    plane.push_back(read_obj_file(plane_dir+"plane_right_hex.obj"));
    plane[7]->set_color(0.0, 0.0, 0.0);
    plane[7]->set_texture_combiner(0);
    
    // Vertical flap
    plane.push_back(read_obj_file(plane_dir+"flap_v.obj"));
    plane[8]->set_texture_combiner(2);


    // Relative position
    // Simple and complex
    if(!complex){
        rel_pos.push_back(glm::vec3(0.f, 0.f, 0.f)); // Body
        plane[0]->load_texture2D_simple_bmp("../models/plane/plane_body.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(0.f, 3.8f, -5.13f)); // Back flap
        plane[1]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(4.f, 0.73f, -0.76f)); // L flap
        plane[2]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(-4.f, 0.73f, -0.76f)); // R flap
        plane[3]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(7.11f, 1.13f, 0.08f)); // L turb
        plane[4]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(-7.11f, 1.13f, 0.08f)); // R turb
        plane[5]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(0.f, 0.84f, 0.f)); // L hex
        rel_pos.push_back(glm::vec3(0.f, 0.84f, 0.f)); // R hex
        rel_pos.push_back(glm::vec3(0.f, 2.4f, -4.08f)); // flap V
        plane[8]->load_texture2D_simple_bmp("../models/plane/flap_color.bmp", 138, 256, 256);
    } else {
        rel_pos.push_back(glm::vec3(0.f, 0.f, 0.f)); // Body
        plane[0]->load_texture2D_simple_bmp("../models/complex_plane/body.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(0.f, 0.35f, -3.15f)); // Back flap
        plane[1]->load_texture2D_simple_bmp("../models/complex_plane/body.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(2.47f, 0.67f, 0.f)); // L flap
        plane[2]->load_texture2D_simple_bmp("../models/complex_plane/body.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(-2.47f, 0.67f, 0.f)); // R flap
        plane[3]->load_texture2D_simple_bmp("../models/complex_plane/body.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(5.f, 0.75f, 0.6f)); // L turb
        plane[4]->load_texture2D_simple_bmp("../models/complex_plane/body.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(-5.f, 0.75f, 0.6f)); // R turb
        plane[5]->load_texture2D_simple_bmp("../models/complex_plane/body.bmp", 138, 256, 256);
        rel_pos.push_back(glm::vec3(-0.15f, 1.15f, 0.f)); // L hex
        rel_pos.push_back(glm::vec3(0.15f, 1.15f, 0.f)); // R hex
        rel_pos.push_back(glm::vec3(0.02f, 1.12f, -3.5f)); // flap V
        plane[8]->load_texture2D_simple_bmp("../models/complex_plane/body.bmp", 138, 256, 256);
    }

    my_scene.push_back_objects(plane);

    // Ground
    float floor_height = -1.5f;
    object* ground = read_obj_file("../models/cubo.obj");
    ground->load_texture2D_simple_bmp("../models/ground.bmp", 138, 256, 256);
    ground->set_texture_combiner(2);
    glm::mat4 ground_transf = glm::scale(glm::translate(glm::mat4(1.0), glm::vec3(0, floor_height-.7f, 0)), glm::vec3(80.0, 0.1, 80.0));
    ground->Model(ground_transf);

    my_scene.push_back_object(ground);

    // Tree
    object* tree = read_obj_file("../models/tree.obj");
    tree->load_texture2D_simple_bmp("../models/tree.bmp", 138, 256, 256);
    tree->set_texture_combiner(2);
    tree->Model(glm::translate(glm::mat4(1.f), glm::vec3(0.f, -2.2f, 50.f)));

    my_scene.push_back_object(tree);

    // Tree
    object* tree2 = read_obj_file("../models/tree.obj");
    tree2->load_texture2D_simple_bmp("../models/tree.bmp", 138, 256, 256);
    tree2->set_texture_combiner(2);
    tree2->Model(glm::translate(glm::mat4(1.f), glm::vec3(-20.f, -2.2f, -50.f)));

    my_scene.push_back_object(tree2);

    // Building
    object* build = read_obj_file("../models/building.obj");
    build->set_color(0.5, 0.5, 0.5);
    build->set_texture_combiner(0);
    build->Model(glm::translate(glm::mat4(1.f), glm::vec3(30.f, -2.2f,10.f)));

    my_scene.push_back_object(build);
    
    //my_scene.set_width_height(width , height);
    //my_scene.set_shadow_map(0.9,0.0,0.0,0.0);
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glViewport(0, 0, width, height);
    
    float rotation_hex = 0.0;
    glm::vec4 current_cam_pos(camerax, cameray, cameraz, 1.0);
    glm::vec4 current_cam_up(0.f, 1.f, 0.f, 1.f);

    glm::mat4 mat_rot(1.0);


    while (!glfwWindowShouldClose(window))
    {


        if (ortho_per){
           my_scene.perspective(0.75,1.0,0.1,600.0);
        }else{
           my_scene.Ortho3D(-2.0,2.0,-2.0,2.0,0.0,600.0);
        }


        // Calculate rotations
        float rot_rate = 0.025;
        //Left and right
        worldy = (worldy - flap_v*rot_rate);
        if(worldy < -360.0 || worldy > 360.0) worldy = 0.0;
        //Up and down
        float limit_rx = 40.0;
        worldx = (worldx - flap_h*rot_rate);
        if(worldx < -limit_rx) { worldx = -limit_rx; flap_h = 0.0; }
        else if(worldx > limit_rx) { worldx = limit_rx; flap_h = 0.0; }

        if(landing_takeoff) {
            // Lock rotation to standard up
            if(worldx < 0) worldx += 0.1;
            else worldx -= 0.1;
        }

        glm::mat4 mat_rot_x = glm::rotate(glm::mat4(1.0f), glm::radians(worldx), glm::vec3(1.0f, 0.0f, 0.0f));
        glm::mat4 mat_rot_y = glm::rotate(glm::mat4(1.0f), glm::radians(worldy), glm::vec3(0.0f, 1.0f, 0.0f));


        mat_rot = mat_rot_y * mat_rot_x;

        // Transformations
        plane[0]->Model(mat_rot * plane_scale);

        /* Flaps */
        for (int i = 1; i < 4; i++) {
            if(i == 1) cout << rel_pos[i].x << " " << rel_pos[i].y << " " << rel_pos[i].z << endl;
            glm::mat4 flap_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[i]);
            glm::mat4 flap_rotation = glm::rotate(glm::mat4(1.f), glm::radians(flap_h * 45.f), glm::vec3(1.f, 0.f, 0.f));
            glm::mat4 flap_to_pos = glm::translate(glm::mat4(1.f), rel_pos[i]);
            plane[i]->Model(mat_rot * plane_scale * flap_to_pos * flap_rotation * flap_to_origin);
        }

        /* Turb */
        // Left
        glm::mat4 lturb_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[4]);
        glm::mat4 lturb_rotation = glm::rotate(glm::mat4(1.f), glm::radians(turb_rotate), glm::vec3(1.f, 0.f, 0.f));
        glm::mat4 lturb_to_pos = glm::translate(glm::mat4(1.f), rel_pos[4]);
        plane[4]->Model(mat_rot * plane_scale * lturb_to_pos * lturb_rotation * lturb_to_origin);

        // Right
        glm::mat4 rturb_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[5]);
        glm::mat4 rturb_rotation = glm::rotate(glm::mat4(1.f), glm::radians(turb_rotate), glm::vec3(1.f, 0.f, 0.f));
        glm::mat4 rturb_to_pos = glm::translate(glm::mat4(1.f), rel_pos[5]);
        plane[5]->Model(mat_rot * plane_scale * rturb_to_pos * rturb_rotation * rturb_to_origin);

        /* Helix */
        // Left hex
        glm::mat4 lhex_to_origin = glm::translate(glm::mat4(1.f), -(rel_pos[4] + rel_pos[6]));
        glm::mat4 lhex_rotation = glm::rotate(glm::mat4(1.f), glm::radians(rotation_hex), glm::vec3(0.f, 1.f, 0.f));
        glm::mat4 lhex_to_rel_pos = glm::translate(glm::mat4(1.f), rel_pos[6]);
        plane[6]->Model(mat_rot * plane_scale * lturb_to_pos * lturb_rotation * lhex_to_rel_pos * lhex_rotation * lhex_to_origin);
        // Right hex
        glm::mat4 rhex_to_origin = glm::translate(glm::mat4(1.f), -(rel_pos[5] + rel_pos[7]));
        glm::mat4 rhex_rotation = glm::rotate(glm::mat4(1.f), glm::radians(-rotation_hex), glm::vec3(0.f, 1.f, 0.f));
        glm::mat4 rhex_to_rel_pos = glm::translate(glm::mat4(1.f), rel_pos[7]);
        plane[7]->Model(mat_rot * plane_scale * rturb_to_pos * rturb_rotation * rhex_to_rel_pos * rhex_rotation * rhex_to_origin);

        /* Vertical flap */
        glm::mat4 flapv_to_origin = glm::translate(glm::mat4(1.f), -rel_pos[8]);
        glm::mat4 flapv_rotation = glm::rotate(glm::mat4(1.f), glm::radians(flap_v * 45.f), glm::vec3(0.f, 1.f, 0.f));
        glm::mat4 flapv_to_pos = glm::translate(glm::mat4(1.f), rel_pos[8]);
        plane[8]->Model(mat_rot * plane_scale * flapv_to_pos * flapv_rotation * flapv_to_origin);

        if (posy>floor_height){
            if (rotation_hex < 360.f)
                rotation_hex += 0.30f;
            else
                rotation_hex = 0;
        }


        // Calculate camera position and up
        glm::vec4 target_cam_pos = mat_rot * glm::vec4(camerax, cameray, cameraz, 1.0f);
        glm::vec4 target_cam_up = mat_rot * glm::vec4(0.f, 1.f, 0.f, 1.f);

        // Calculate new position
        float speed = .03f;
        glm::vec4 new_pos = plane[0]->get_forward() * speed * move_dir;
        posx += new_pos[0];
        posy += new_pos[1];
        posz += new_pos[2];

        if(posy < floor_height + 2.f && !landing_takeoff && !on_land ) posy = floor_height+2.f;

        // If landing or taking off
        if(landing_takeoff) {
            if(!on_land) {
                posy -= 0.007;
                if (posy <= floor_height) {
                    landing_takeoff = false;
                    on_land = true;
                }
            } else {
                float target_height = 7.f;
                posy += 0.007;
                if(posy >= target_height) {
                    landing_takeoff = false;
                    on_land = false;
                }
            }
        }

        for(int i=0;i<9;i++){
            plane[i]->push_left_matrix(glm::translate(glm::mat4(1.f), glm::vec3(posx, posy, posz)));
        }
        
        // Calculate delay camera
        float lag_speed = 0.002;
        target_cam_pos  += glm::vec4(posx, posy, posz, 0.0f);
        current_cam_pos = glm::mix(current_cam_pos, target_cam_pos, lag_speed);
        current_cam_up = glm::mix(current_cam_up, target_cam_up, lag_speed);


        // Focus on object
        my_scene.LookAt(current_cam_pos[0], current_cam_pos[1], current_cam_pos[2], posx, posy, posz, current_cam_up[0], current_cam_up[1], current_cam_up[2]);

        // Shadow
        my_scene.set_shadow_LookAt(20.0, 100.0, 0.0, posx, posy, posz, 1.0, 0.0, 0.0);

        // my_scene.perspective(.15, 1.0, 10.0, 200.0);
        // my_scene.LookAt(0.0, 100.0, 0.0, posx, posy, posz, 1.0, 0.0, 0.0);

        my_scene.render();              
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
 
    glfwDestroyWindow(window);
 
    glfwTerminate();
    exit(EXIT_SUCCESS);
}
