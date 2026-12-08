#pragma once
#include <string>
#include <iostream>
#include <glad/glad.h>

namespace Renderer
{
    class shaderProgram
    {
    public:
        // конструктор / деструктор
        shaderProgram(const std::string &vertexShader, const std::string &fragmentShader);
        ~shaderProgram();

        // Запрет на конструктор без параметров
        shaderProgram() = delete;

        // Запрет на конструктор копирования и передачу класса shaderProgram в конструктор
        shaderProgram(shaderProgram &) = delete;

        // Запрет на оператор присваивания
        shaderProgram &operator=(const shaderProgram &) = delete;

        // move operator
        shaderProgram &operator=(shaderProgram &&shaderProg) noexcept;

        // move конструктор
        shaderProgram(shaderProgram &&shaderProg) noexcept;

        bool isCompiled() const { return this->m_isCompiled; }
        void use() const;

    private:
        bool createShader(const std::string &source, const GLenum shaderType, GLuint &shader_ID);
        bool m_isCompiled = false;
        GLuint m_ID = 0;
    };
}
