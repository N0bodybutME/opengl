#include <stdio.h>
#include <stdlib.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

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
        800, 600, "TRIANGLE", NULL, NULL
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
    float pos[6] = {
        -0.5f, -0.5f,    
         0.5f,  0.5f,
         0.5f, -0.5f
    };

    unsigned int buffer; // buffer   
    glGenBuffers(1,&buffer);  // to generate buffer of memory , 'typedef void (GLAPIENTRY * PFNGLGENBUFFERSPROC) (GLsizei n, GLuint* buffers);' , GLsizei is no. of buffer to be generated , GLuint is a pointer to the memory we want to write , it also returns id of the buffer that is generated
    glBindBuffer(GL_ARRAY_BUFFER,buffer); // to select a buffer , it called binding in opengl
    glBufferData(GL_ARRAY_BUFFER,sizeof(pos)*sizeof(float),pos,GL_STATIC_DRAW); // to specfiy how large it is 


    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(float)*2,0); // 0 = index of the target vertex , 2 = no. of values each vertex pos contaisn , type of value , For glVertexAttribPointer, specifies whether fixed-point data values should be normalized (GL_TRUE) or converted directly as fixed-point values (GL_FALSE) when they are accessed. , offset between attris


    char vertexShader[] =
                        "#version 330 core\n"
                        "layout(location = 0) in vec4 position;\n"
                        "void main(){\n"
                        "   gl_Position = position;\n"
                        "}\n";

    char fragmentShader[] =
                        "#version 330 core\n"
                        "layout(location = 0) out vec4 color;\n"
                        "void main(){\n"
                        "   color = vec4(0.71,0.73,0.55,1.0);\n"
                        "}\n";

    unsigned int shader = CreateShader(vertexShader,fragmentShader);
    glUseProgram(shader);

    while (!glfwWindowShouldClose(window)){
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);


        glDrawArrays(GL_TRIANGLES,0,3); // we dont need to specfy the location of buffer , it use the one which is currectly bind 

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}