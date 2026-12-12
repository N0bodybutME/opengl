#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <windows.h>

#define GLCall(func) \
    do{\
        GLClearError();\
        func;\
        GLLogCall(#func, __FILE__, __LINE__);\
    }while(0)

static void GLClearError(){
    while(glGetError());
}

static bool GLLogCall(const char* func, const char* file, int line){
    GLenum error = glGetError();
    while(error){
        printf("[OpenGL Error] (%d)\n",error);
        printf("File: %s\n",file);
        printf("Line: %d\n",line);
        printf("Function: %s\n",func);
        error = glGetError();
        return false;
    }
    return true;
}

typedef struct ShaderProgramSource{
    char* VertexSource;
    char* FragmentSource;
} ShaderProgramSource;

static int append_line(char **dst, size_t *dst_len, const char *line) {
    size_t line_len = strlen(line);
    char *grown = realloc(*dst, *dst_len + line_len + 1);
    if (grown == NULL) {
        return 0;
    }
    *dst = grown;
    memcpy(*dst + *dst_len, line, line_len + 1); // includes '\0'
    *dst_len += line_len;
    return 1;
}

ShaderProgramSource ShaderSeprater(const char *filepath) {
    ShaderProgramSource source = {NULL, NULL};
    size_t vertex_len = 0;
    size_t fragment_len = 0;
    const char *type = NULL;

    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        printf("Failed to open shader file: %s\n", filepath);
        return source;
    }

    char buff[1024];
    const char *vertexToken = "#shader vertex";
    const char *fragmentToken = "#shader fragment";

    while (fgets(buff, sizeof(buff), fp) != NULL) {
        if (strstr(buff, vertexToken) != NULL) {
            type = "vertex";
        } else if (strstr(buff, fragmentToken) != NULL) {
            type = "fragment";
        } else if (type != NULL) {
            if (strcmp(type, "vertex") == 0) {
                if (!append_line(&source.VertexSource, &vertex_len, buff)) {
                    perror("realloc failed for VertexSource");
                    break;
                }
            } else if (strcmp(type, "fragment") == 0) {
                if (!append_line(&source.FragmentSource, &fragment_len, buff)) {
                    perror("realloc failed for FragmentSource");
                    break;
                }
            }
        }
    }

    fclose(fp);
    return source;
}

static unsigned int CompileShader(unsigned int type , const char* source){
    unsigned int id = glCreateShader(type);
    const char* src = source;
    glShaderSource(id,1,&src,NULL);
    glCompileShader(id);

    int result;
    glGetShaderiv(id,GL_COMPILE_STATUS, &result);

    if(!result){
        int len;
        glGetShaderiv(id,GL_INFO_LOG_LENGTH,&len);
        char* msg = malloc(len*sizeof(char));
        glGetShaderInfoLog(id,len,&len,msg);
        printf("FAILED---------\nName=%s\n",(type == GL_VERTEX_SHADER ? "vertex" : "fragment"));
        printf("%s",msg);

        free(msg);

        glDeleteShader(id);
        return 0;
    }

    return id;
}

static int CreateShader(const char* vertexShader,
                        const char* fragmentShader) {
            unsigned int program = glCreateProgram();        
            unsigned int vs = CompileShader(GL_VERTEX_SHADER,vertexShader);        
            unsigned int fs = CompileShader(GL_FRAGMENT_SHADER,fragmentShader);  
            
            glAttachShader(program,vs);
            glAttachShader(program,fs);
            glLinkProgram(program);
            glValidateProgram(program);

            glDeleteShader(vs);
            glDeleteShader(fs);

            return program;
        }


int main(void)
{
    if (!glfwInit()){
        printf("GLFW initialization failed!\n");
        return -1;
    }

    GLFWwindow *window = glfwCreateWindow(
        1200, 800, "RASHI", NULL, NULL
    );

    if (!window){
        printf("Window creation failed!\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK){
        printf("GLEW initialization failed!\n");
        glfwTerminate();
        return -1;
    }

    printf("OpenGL version: %s\n", glGetString(GL_VERSION)); // to get the version
    printf("Renderer: %s\n", glGetString(GL_RENDERER));

    /* 
       vertex buffer = similiar to buffer (buffer - memory , array of bits of memory ... ) , however its located in gpu , in our vram
       so , we will store something in our gpu (vertices) , and then we will issue draw call , which is called draw command 
       in simple words telling gpu that 'u know that batch of bold of data u got there in ur vram , read from it and draw it on the screen'
       we need to specfy how to read and interprte that data and put into the screen 
    */

    // this is our vertex buffer
    float pos[] = {
        -0.4f, -0.9f,    
         0.4f, -0.9f,
         0.7f,  0.3f,
        -0.7f,  0.2f,
        0.0f, 1.0f
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0,
        3, 2, 4
    };

    unsigned int buffer; // buffer   
    glGenBuffers(1,&buffer);  // to generate buffer of memory , 'typedef void (GLAPIENTRY * PFNGLGENBUFFERSPROC) (GLsizei n, GLuint* buffers);' , GLsizei is no. of buffer to be generated , GLuint is a pointer to the memory we want to write , it also returns id of the buffer that is generated
    glBindBuffer(GL_ARRAY_BUFFER,buffer); // to select a buffer , it called binding in opengl
    glBufferData(GL_ARRAY_BUFFER,sizeof(pos),pos,GL_STATIC_DRAW); // to specfiy how large it is 


    unsigned int vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(float)*2,0); // 0 = index of the target vertex , 2 = no. of values each vertex pos contaisn , type of value , For glVertexAttribPointer, specifies whether fixed-point data values should be normalized (GL_TRUE) or converted directly as fixed-point values (GL_FALSE) when they are accessed. , offset between attris

    unsigned int ibo; // buffer   
    glGenBuffers(1,&ibo);  // to generate buffer of memory , 'typedef void (GLAPIENTRY * PFNGLGENBUFFERSPROC) (GLsizei n, GLuint* buffers);' , GLsizei is no. of buffer to be generated , GLuint is a pointer to the memory we want to write , it also returns id of the buffer that is generated
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ibo); // to select a buffer , it called binding in opengl
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(indices),indices,GL_STATIC_DRAW);

    ShaderProgramSource source = ShaderSeprater("src/res/shaders/basic.shader");
    unsigned int shader = CreateShader(source.VertexSource, source.FragmentSource);
    glUseProgram(shader);

    while (!glfwWindowShouldClose(window)){
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        GLClearError();
        GLCall(glDrawElements(GL_TRIANGLES,9,GL_INT,0)); // we dont need to specfy the location of buffer , it use the one which is currectly bind 
    
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}