#include "Shader.h"
Shader::Shader(std::string name, bool isGraphicsProgram){
    if(isGraphicsProgram){
        name="./Graphics/Shaders/" + name;
        std::string vs = LoadShaderFromFile(name+".vs");
        std::string fs = LoadShaderFromFile(name+".fs");
        m_ID = CreateShader(vs.c_str(), fs.c_str());
        return;
    }
    name = "./Graphics/Shaders/" + name;
    std::string cs = LoadShaderFromFile(name+".cs");
    m_ID = CreateShader(cs.c_str());
}
Shader::~Shader(){
    glDeleteProgram(m_ID);
}
int Shader::getUniform(const char* name){
    return glGetUniformLocation(m_ID, name);
}
unsigned Shader::getProgram(){
    return m_ID;
}
void Shader::Use(){
    glUseProgram(m_ID);
}
std::string Shader::LoadShaderFromFile(std::string path){
    FILE* file=fopen(path.c_str(),"rt");
    fseek(file,0,SEEK_END);
    unsigned long length=ftell(file);
    char* data=new char[length+1];
    memset(data,0,length+1);
    fseek(file,0,SEEK_SET);
    fread(data,1,length,file);
    fclose(file);
    std::string src(data);
    delete [] data;
    return src;
}
unsigned int Shader::CreateShader(const char* computeShader){
    unsigned int program=glCreateProgram();
    unsigned int cs=CompileShader(GL_COMPUTE_SHADER,computeShader);
    glAttachShader(program, cs);
    glLinkProgram(program);
    glValidateProgram(program);
    glDeleteShader(cs);
    return program;
}
unsigned int Shader::CreateShader(const char* vertexShader, const char* fragmentShader){
    unsigned int program=glCreateProgram();
    unsigned int vs=CompileShader(GL_VERTEX_SHADER,vertexShader);
    unsigned int fs=CompileShader(GL_FRAGMENT_SHADER,fragmentShader);
    glAttachShader(program,vs);
    glAttachShader(program,fs);
    glLinkProgram(program);
    glValidateProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}
unsigned int Shader::CompileShader(unsigned int type, const char* source){
    unsigned int id = glCreateShader(type);

    glShaderSource(id, 1, &source, nullptr);
    glCompileShader(id);
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS,&result);
    if(!result){
        int length;
        glGetShaderiv(id,GL_INFO_LOG_LENGTH,&length);
        char errMessage[length];
        glGetShaderInfoLog(id, length,&length, errMessage);
        std::cout << "Couldn't Load " << (type==GL_VERTEX_SHADER?"Vertex": type==GL_FRAGMENT_SHADER? "Fragment" : "Compute")<<"Shader"<< std::endl;
        std::cout << errMessage << std::endl;
        glDeleteShader(id);
        return 0;
    }
    return id;
}