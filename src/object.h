#ifndef OBJECT_H__
#define OBJECT_H__

#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <string.h>
#include <iostream>
#include <fstream>
#include "utils.h"
using namespace std;
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include "texture.h"

class scene;
class object{
   public:
      friend class scene;
      object(); 

      object(int v_number,int i_number, GLfloat *Vertices,GLushort *index);

      ~object();
      bool get_skybox() { return skybox; }
      void set_color(float r,float g,float b);
      void set_shininess(float shininess){Shininess = shininess;};
      void set_strength(float strength){Strength = strength;};
      void set_skybox(bool b) { skybox = b; }
      void Model(glm::mat4 model_matrix);
      void push_right_matrix(glm::mat4 matrix);
      void push_left_matrix(glm::mat4 matrix);
      glm::mat4 get_Model_matrix();
      void set_wireframe(bool on_wireframe){wireframe =  on_wireframe;};
      void load_texture2D_simple_bmp(const char* name, int header_size, int Width, int Height, int BGR);
      friend class scene;

      void set_light_affects(bool val);
   private:
      void render(GLint position,GLint normal, GLint texcoord);
      void render_skybox(GLint position, GLint normal, GLint texcoord);
      bool indexed;
      bool wireframe;
      bool no_normal;
      bool skybox;
      float color[3];
      float Shininess;
      float Strength;
      bool no_texture;
      int lightAffect;
      glm::mat4 Model_matrix;
      GLuint VBO;
      GLuint EBO;
      int v_number;
      int i_number;
      Texture* my_texture;

};
object::~object(){
   glDeleteBuffers(1, &VBO);
   if(indexed)
     glDeleteBuffers(1, &EBO);
}
object::object(){
   indexed = true;
   wireframe = false;
   no_normal = true;
   CreateVertexBufferTriangle(VBO,EBO,v_number,i_number);
   color[0] = color[1] = color[2] = 1.0;
   Shininess = 50.0;
   Strength = 1.0;
   Model_matrix = glm::mat4(1.0);
   //my_texture = new Texture();
   skybox=false;
   lightAffect = 1;
};



object::object(int v_number,int i_number, GLfloat *Vertices,GLushort *index):v_number(v_number),i_number(i_number){
    indexed = true;
    wireframe = false; 
    no_normal = false;
    no_texture = false;
    glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)*v_number*8, Vertices, GL_STATIC_DRAW);
 	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(GLushort)*i_number, index, GL_STATIC_DRAW);
    color[0] = color[1] = color[2] = 1.0;
    Shininess = 50.0;
    Strength = 1.0;
    Model_matrix = glm::mat4(1.0);
    skybox = false;
    lightAffect = 1;
}

void object::set_light_affects(bool val) {
    if (val)
        lightAffect = 1;
    else
        lightAffect = 0;
}

void object::load_texture2D_simple_bmp(const char* name, int header_size, int Width, int
    Height, int BGR = 0) {
    if (no_texture) {
        cout << "Object without uv " << endl;
        exit(1);
    }

    if (skybox)
    {
        my_texture = new Texture(GL_TEXTURE_CUBE_MAP, name);
        std::cout << "Load simple bmp" << std::endl;
        my_texture->Load_simple_bmp(header_size, Width, Height, BGR);
    }
    else {
        my_texture = new Texture(GL_TEXTURE_2D, name);
        std::cout << "Load simple bmp" << std::endl;
        my_texture->Load_simple_bmp(header_size, Width, Height, BGR);
    }
    
}


void object::set_color(float r,float g,float b){
  color[0] = r;
  color[1] = g;
  color[2] = b;
  return;
}

void object::Model(glm::mat4 model_matrix){
    Model_matrix = model_matrix;
    return;
}

void object::push_right_matrix(glm::mat4 matrix){
   Model_matrix = Model_matrix*matrix;
}
void object::push_left_matrix(glm::mat4 matrix){
   Model_matrix = matrix*Model_matrix;
}

glm::mat4 object::get_Model_matrix(){
   return Model_matrix;
}

void object::render(GLint position,GLint normal, GLint texcoord){
   if(no_normal){
      glBindBuffer(GL_ARRAY_BUFFER, VBO);
      glVertexAttribPointer(position, 3, GL_FLOAT, GL_FALSE, 0, 0);
   
      if(!wireframe){
         if(!(indexed)){
            glDrawArrays(GL_TRIANGLES, 0, v_number);
         }else{
               glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
               glDrawElements(GL_TRIANGLES,i_number,GL_UNSIGNED_SHORT,NULL);
         }
      
      }else{
         glPolygonMode(GL_FRONT, GL_LINE);
         glPolygonMode(GL_BACK, GL_LINE);
         if(!(indexed)){
            glDrawArrays(GL_TRIANGLES, 0, v_number);
         }else{
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
            glDrawElements(GL_TRIANGLES,i_number,GL_UNSIGNED_SHORT,NULL);
         }
         glPolygonMode(GL_FRONT, GL_FILL);
         glPolygonMode(GL_BACK, GL_FILL);
      
      }
   }
   else{


       if (skybox)
       {
           glDepthMask(GL_FALSE);
          
       }
       if (no_texture)
       {
           glBindBuffer(GL_ARRAY_BUFFER, VBO);
           glVertexAttribPointer(position, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), 0);
           glVertexAttribPointer(normal, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

       }

       else {
           

           glBindBuffer(GL_ARRAY_BUFFER, VBO);
           glVertexAttribPointer(position, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0);
           glVertexAttribPointer(normal, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)
               (3 * sizeof(float)));
           glVertexAttribPointer(texcoord, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
               (void*)(6 * sizeof(float)));
          
       }

       if (skybox)
       {
           glDepthMask(GL_TRUE);
       }

       
       

       if (!wireframe) {
           if (!(indexed)) {
               glDrawArrays(GL_TRIANGLES, 0, v_number);
           }
           else {
               glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
               glDrawElements(GL_TRIANGLES, i_number, GL_UNSIGNED_SHORT, NULL);
           }

       }
       else {
           glPolygonMode(GL_FRONT, GL_LINE);
           glPolygonMode(GL_BACK, GL_LINE);
           if (!(indexed)) {
               glDrawArrays(GL_TRIANGLES, 0, v_number);
           }
           else {
               glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
               glDrawElements(GL_TRIANGLES, i_number, GL_UNSIGNED_SHORT, NULL);
           }
           glPolygonMode(GL_FRONT, GL_FILL);
           glPolygonMode(GL_BACK, GL_FILL);

       }

       


       

       
       
   }

   

}

void object::render_skybox(GLint position, GLint normal, GLint texcoord)
{
    glDepthMask(GL_FALSE);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(position, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0);
    glVertexAttribPointer(normal, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)
        (3 * sizeof(float)));
    glVertexAttribPointer(texcoord, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
        (void*)(6 * sizeof(float)));

    glPolygonMode(GL_FRONT, GL_LINE);
    glPolygonMode(GL_BACK, GL_LINE);
    if (!(indexed)) {
        glDrawArrays(GL_TRIANGLES, 0, v_number);
    }
    else {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glDrawElements(GL_TRIANGLES, i_number, GL_UNSIGNED_SHORT, NULL);
    }
    glPolygonMode(GL_FRONT, GL_FILL);
    glPolygonMode(GL_BACK, GL_FILL);
    glDepthMask(GL_TRUE);
}

#endif
