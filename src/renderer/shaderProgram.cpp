#include "shaderProgram.h"

namespace Renderer
{
    shaderProgram::shaderProgram(const std::string &vertexShader, const std::string &fragmentShader)
    {
        GLuint vertexShaderID;

        if (!createShader(vertexShader, GL_VERTEX_SHADER, vertexShaderID))
        {
            std::cerr << "VERTEX SHADER complie-time error" << '\n';
            return;
        }

        GLuint fragmentShaderID;

        if (!createShader(fragmentShader, GL_FRAGMENT_SHADER, fragmentShaderID))
        {
            std::cerr << "VERTEX SHADER complie-time error" << '\n';
            glDeleteShader(vertexShaderID);
            return;
        }

        m_ID = glCreateProgram();

        glAttachShader(m_ID, vertexShaderID);
        glAttachShader(m_ID, fragmentShaderID);
        glLinkProgram(m_ID);

        GLint success;
        glGetProgramiv(m_ID, GL_LINK_STATUS, &success);
        if (!success)
        {
            GLchar infoLog[1024];
            glGetShaderInfoLog(m_ID, 1024, nullptr, infoLog);
            std::cerr << "ERROR SHADER link time error:\n"
                      << infoLog << '\n';
            return;
        }
        else
        {
            this->m_isCompiled = true;
        }

        glDeleteShader(vertexShaderID);
        glDeleteShader(fragmentShaderID);
    }

    bool shaderProgram::createShader(const std::string &source, const GLenum shaderType, GLuint &shader_ID)
    {
        shader_ID = glCreateShader(shaderType);
        const char *code = source.c_str();
        glShaderSource(shader_ID, 1, &code, nullptr);
        glCompileShader(shader_ID);

        GLint success;
        glGetShaderiv(shader_ID, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            GLchar infoLog[1024];
            glGetShaderInfoLog(shader_ID, 1024, nullptr, infoLog);
            std::cerr << "ERROR SHADER compile time error:\n"
                      << infoLog << '\n';
            return false;
        }

        return true;
    }

    void shaderProgram::use() const
    {
        glUseProgram(m_ID);
    }

    shaderProgram::~shaderProgram()
    {
        glDeleteProgram(m_ID);
    }

    // релализация move операций

    shaderProgram &shaderProgram::operator=(shaderProgram &&shaderProg) noexcept
    {
        glDeleteProgram(m_ID);
        m_ID = shaderProg.m_ID;
        m_isCompiled = shaderProg.m_isCompiled;

        shaderProg.m_ID = 0;
        shaderProg.m_isCompiled = false;
        return *this;
    }

    shaderProgram::shaderProgram(shaderProgram &&shaderProg) noexcept
    {
        m_ID = shaderProg.m_ID;
        m_isCompiled = shaderProg.m_isCompiled;

        shaderProg.m_ID = 0;
        shaderProg.m_isCompiled = false;
    }

}
