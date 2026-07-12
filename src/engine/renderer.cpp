#include "renderer.hpp"

#include "utils.hpp"

#include <glm/ext/matrix_clip_space.hpp>

#include <vector>
Renderer::Renderer() {
    // Initilize the shader
    m_QuadShader.compile(utils::getResource("shaders/vertex.glsl"),
                         utils::getResource("shaders/fragment.glsl"));
    m_QuadShader.use();
    GLint samplers[MAX_TEXTURE_COUNT];
    for (int i = 0; i < MAX_TEXTURE_COUNT; i++) {
        samplers[i] = i;
    }
    m_QuadShader.setUniform1iv("uTextures", MAX_TEXTURE_COUNT, samplers);

    // Set vertex attributes
    m_Buffer = std::make_unique<Vertex[]>(MAX_VERTEX_COUNT);

    glCreateVertexArrays(1, &m_Vao);
    glBindVertexArray(m_Vao);

    glCreateBuffers(1, &m_Vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_Vbo);
    glBufferData(GL_ARRAY_BUFFER, MAX_VERTEX_COUNT * sizeof(Vertex), nullptr,
                 GL_DYNAMIC_DRAW);

    glEnableVertexArrayAttrib(m_Vao, 0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, position));

    glEnableVertexArrayAttrib(m_Vao, 1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, color));

    glEnableVertexArrayAttrib(m_Vao, 2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, texCoords));

    glEnableVertexArrayAttrib(m_Vao, 3);
    glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, texIndex));

    glEnableVertexArrayAttrib(m_Vao, 4);
    glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (const void *)offsetof(Vertex, isText));

    // Set Indices
    uint32_t indices[MAX_INDEX_COUNT]{0};
    uint32_t offset = 0;
    for (uint32_t i = 0; i < MAX_INDEX_COUNT; i += 6) {
        indices[i + 0] = 0 + offset;
        indices[i + 1] = 1 + offset;
        indices[i + 2] = 2 + offset;

        indices[i + 3] = 2 + offset;
        indices[i + 4] = 3 + offset;
        indices[i + 5] = 0 + offset;
        offset += 4;
    }
    glCreateBuffers(1, &m_Ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_Ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
                 GL_STATIC_DRAW);

    //Set default white texture
    glCreateTextures(GL_TEXTURE_2D, 1, &m_WhiteTextureId);
    glBindTexture(GL_TEXTURE_2D, m_WhiteTextureId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    uint32_t whiteColor = 0xFFFFFFFF;
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 &whiteColor);

    m_TextureSlots[0] = m_WhiteTextureId;

    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &m_Maxwidth);
}

void Renderer::shutdown() {
    glDeleteVertexArrays(1, &m_Vao);
    glDeleteBuffers(1, &m_Vbo);
    glDeleteBuffers(1, &m_Ibo);

    for (auto i = 0; i < MAX_TEXTURE_COUNT; i++)
        glDeleteTextures(1, &m_TextureSlots[i]);

    m_QuadShader.Delete();
}

Renderer::~Renderer() = default;

void Renderer::beginBatch() {
    glClearColor(0.0546f, 0.0546f, 0.0546f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    m_QuadShader.use();
    m_BufferPtr = m_Buffer.get();
}

void Renderer::endBatch() {
    const glm::mat4 projection =
        glm::ortho(0.0f, WINDOW_WIDTH, WINDOW_HEIGHT, 0.0f, 0.0f, 1.0f);
    m_QuadShader.setMatrix4("projection", projection);

    GLsizeiptr size = (uint8_t *)m_BufferPtr - (uint8_t *)m_Buffer.get();
    glBindBuffer(GL_ARRAY_BUFFER, m_Vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, size, m_Buffer.get());
}

void Renderer::drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                        const glm::vec4 &color) {
    drawQuad(position, size, color, m_WhiteTextureId);
}
void Renderer::drawQuad(const glm::vec2 &position, const glm::vec2 &size,
                        const glm::vec4 &color, GLuint textureID) {
    if (m_IndexCount >= MAX_INDEX_COUNT || m_TextureSlotIndex > 31) {
        endBatch();
        flush();
        beginBatch();
    }
    float textureIndex = 0.0f;
    if (textureID != m_WhiteTextureId) {
        for (uint32_t i = 0; i < m_TextureSlotIndex; i++) {
            if (m_TextureSlots[i] == textureID) {
                textureIndex = (float)i;
                break;
            }
        }
        if (textureIndex == 0.0f) {
            textureIndex = (float)m_TextureSlotIndex;
            m_TextureSlots[m_TextureSlotIndex] = textureID;
            m_TextureSlotIndex++;
        }
    }

    m_BufferPtr->position = {position.x, position.y};
    m_BufferPtr->color = color;
    m_BufferPtr->texCoords = {0.0f, 0.0f};
    m_BufferPtr->texIndex = textureIndex;
    m_BufferPtr->isText = 0.0f;
    m_BufferPtr++;

    m_BufferPtr->position = {position.x + size.x, position.y};
    m_BufferPtr->color = color;
    m_BufferPtr->texCoords = {1.0f, 0.0f};
    m_BufferPtr->texIndex = textureIndex;
    m_BufferPtr->isText = 0.0f;
    m_BufferPtr++;

    m_BufferPtr->position = {position.x + size.x, position.y + size.y};
    m_BufferPtr->color = color;
    m_BufferPtr->texCoords = {1.0f, 1.0f};
    m_BufferPtr->texIndex = textureIndex;
    m_BufferPtr->isText = 0.0f;
    m_BufferPtr++;

    m_BufferPtr->position = {position.x, position.y + size.y};
    m_BufferPtr->color = color;
    m_BufferPtr->texCoords = {0.0f, 1.0f};
    m_BufferPtr->texIndex = textureIndex;
    m_BufferPtr->isText = 0.0f;
    m_BufferPtr++;

    m_IndexCount += 6;
}

GLuint Renderer::loadTexture(const std::string &imageFilePath) {
    GLuint id;
    int widthImg, heightImg, numColCh;

    unsigned char *bytes =
        stbi_load(imageFilePath.c_str(), &widthImg, &heightImg, &numColCh, 0);
    if (!bytes) {
        utils::log("[ERROR](Texture) Image File " + std::string(imageFilePath) +
                   " could not be loaded.");
    }
    glCreateTextures(GL_TEXTURE_2D, 1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    if (numColCh == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, widthImg, heightImg, 0, GL_RGB,
                     GL_UNSIGNED_BYTE, bytes);
    } else if (numColCh == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, widthImg, heightImg, 0, GL_RGBA,
                     GL_UNSIGNED_BYTE, bytes);
    } else {
        utils::log("[ERROR](Texture) Invalid image type");
    }

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(bytes);
    return id;
}

void Renderer::flush() {
    for (uint32_t i = 0; i < m_TextureSlotIndex; i++) {
        glBindTextureUnit(i, m_TextureSlots[i]);
    }
    glBindVertexArray(m_Vao);
    glDrawElements(GL_TRIANGLES, m_IndexCount, GL_UNSIGNED_INT, nullptr);
    m_IndexCount = 0;
}
Text::Text(Renderer *renderer, const char *fontFilePath, int height)
    : m_Renderer(renderer) {
    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {
        utils::log("[ERROR](Text) Could not init FreeType Library");
    }
    FT_Face face;
    if (FT_New_Face(ft, fontFilePath, 0, &face)) {
        utils::log("[ERROR](Text) Failed to load font");
    }

    FT_Set_Pixel_Sizes(face, 0, height);
    FT_GlyphSlot g = face->glyph;

    // unsigned int roww = 0;
    unsigned int rowh = 0;

    unsigned int rowWidth = 0;
    unsigned int rowHeight = 0;

    memset(m_Characters, 0, sizeof m_Characters);

    for (int i = 32; i < 128; i++) {
        if (FT_Load_Char(face, i, FT_LOAD_RENDER)) {
            utils::log("[WARNING](Text)Loading character" + std::string(1, i) +
                       " failed");
            continue;
        }
        rowWidth += g->bitmap.width + 1;
        rowHeight = std::max(rowHeight, g->bitmap.rows);

        if ((unsigned int)m_Renderer->m_Maxwidth <=
            g->bitmap.width + rowWidth + 1) {
            m_TextureWidth = std::max(m_TextureWidth, rowWidth);
            m_TextureHeight += rowWidth;
            rowWidth = 0;
            rowHeight = 0;
        }
    }

    m_TextureWidth = std::max(m_TextureWidth, rowWidth);
    m_TextureHeight += rowHeight;

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    GLuint textureID;
    glCreateTextures(GL_TEXTURE_2D, 1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, m_TextureWidth, m_TextureHeight, 0,
                 GL_RED, GL_UNSIGNED_BYTE, 0);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned int offsetX = 0;
    unsigned int offsetY = 0;

    rowh = 0;

    for (int i = 32; i < 128; i++) {
        if (FT_Load_Char(face, i, FT_LOAD_RENDER)) {
            //utils::log("Loading character" << i << "failed!")
            continue;
        }
        if ((unsigned int)m_Renderer->m_Maxwidth <=
            g->bitmap.width + offsetX + 1) {
            offsetY += rowh;
            rowh = 0;
            offsetX = 0;
        }
        glTexSubImage2D(GL_TEXTURE_2D, 0, offsetX, offsetY, g->bitmap.width,
                        g->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE,
                        g->bitmap.buffer);
        m_Characters[i].advance.x = (float)(g->advance.x >> 6);
        m_Characters[i].advance.y = (float)(g->advance.y >> 6);

        m_Characters[i].bitmapW = (float)g->bitmap.width;
        m_Characters[i].bitmapH = (float)g->bitmap.rows;

        m_Characters[i].bitmapL = (float)g->bitmap_left;
        m_Characters[i].bitmapT = (float)g->bitmap_top;

        m_Characters[i].textureOffset.x = offsetX / (float)m_TextureWidth;
        m_Characters[i].textureOffset.y = offsetY / (float)m_TextureHeight;

        rowh = std::max(rowh, g->bitmap.rows);
        offsetX += g->bitmap.width + 1;

        // get the maximum height of all characters
        m_Height = std::max(m_Height, (float)g->bitmap.rows);
    }

    m_Characters[' '].advance.x /= 2;

    glGenerateMipmap(GL_TEXTURE_2D);

    this->m_TextureIndex = (float)m_Renderer->m_TextureSlotIndex;
    m_Renderer->m_TextureSlots[m_Renderer->m_TextureSlotIndex] = textureID;
    m_Renderer->m_TextureSlotIndex++;
}

void Text::write(const std::string &text, glm::vec2 position, glm::vec2 size,
                 const glm::vec4 &color,
                 HorizontalAlignment horizontalAlignment,
                 VerticalAlignment verticalAlignment) {
    size /= glm::vec2(m_Height);

    float maxTop = 0.0f, maxH = 0.0f;
    // Get the length of each line seperated by a "\n" for horizontal alignment
    std::vector<float> linesLength = {0.0f};

    for (const auto &i : text) {
        if (i == '\n') {
            linesLength.push_back(0.0f);
            continue;
        }
        auto &c = m_Characters[(int)i];
        maxTop = std::max(maxTop, c.bitmapT);
        maxH = std::max(maxH, c.bitmapH);
        linesLength.at(linesLength.size() - 1) += c.advance.x * size.x;
    }

    auto totalHeight = linesLength.size() * maxH * 1.2;

    if (verticalAlignment == VerticalAlignment::CENTER) {
        position.y -= totalHeight * size.y / 2;
    } else if (verticalAlignment == VerticalAlignment::TOP) {
        position.y -= totalHeight * size.y;
    }
    const auto originalPos = position;
    uint32_t line = 0;

    for (const auto &i : text) {
        if (i == '\n' || line == 0) {
            position.x = originalPos.x;

            if (horizontalAlignment == HorizontalAlignment::CENTER) {
                position.x -= linesLength.at(line) / 2;
            } else if (horizontalAlignment == HorizontalAlignment::RIGHT) {
                position.x -= linesLength.at(line);
            }

            line++;
            if (i == '\n') {
                position.y += maxH * 1.2 * size.y;
                continue;
            }
        }
        if (m_Renderer->m_IndexCount >= m_Renderer->MAX_INDEX_COUNT ||
            m_Renderer->m_TextureSlotIndex > 31) {
            m_Renderer->endBatch();
            m_Renderer->flush();
            m_Renderer->beginBatch();
        }
        auto &c = m_Characters[(size_t)i];
        auto x = position.x + c.bitmapL * size.x;
        auto y = position.y + (maxH - c.bitmapT) * size.y;

        m_Renderer->m_BufferPtr->position = {x, y};
        m_Renderer->m_BufferPtr->color = color;
        m_Renderer->m_BufferPtr->texCoords = {c.textureOffset.x,
                                              c.textureOffset.y};
        m_Renderer->m_BufferPtr->texIndex = this->m_TextureIndex;
        m_Renderer->m_BufferPtr->isText = 1.0f;
        m_Renderer->m_BufferPtr++;

        m_Renderer->m_BufferPtr->position = {x + c.bitmapW * size.x, y};
        m_Renderer->m_BufferPtr->color = color;
        m_Renderer->m_BufferPtr->texCoords = {
            c.textureOffset.x + c.bitmapW / (float)m_TextureWidth,
            c.textureOffset.y};
        m_Renderer->m_BufferPtr->texIndex = this->m_TextureIndex;
        m_Renderer->m_BufferPtr->isText = 1.0f;
        m_Renderer->m_BufferPtr++;

        m_Renderer->m_BufferPtr->position = {x + c.bitmapW * size.x,
                                             y + c.bitmapH * size.y};
        m_Renderer->m_BufferPtr->color = color;
        m_Renderer->m_BufferPtr->texCoords = {
            c.textureOffset.x + c.bitmapW / (float)m_TextureWidth,
            c.textureOffset.y + c.bitmapH / (float)m_TextureHeight};
        m_Renderer->m_BufferPtr->texIndex = this->m_TextureIndex;
        m_Renderer->m_BufferPtr->isText = 1.0f;
        m_Renderer->m_BufferPtr++;

        m_Renderer->m_BufferPtr->position = {x, y + c.bitmapH * size.y};
        m_Renderer->m_BufferPtr->color = color;
        m_Renderer->m_BufferPtr->texCoords = {
            c.textureOffset.x,
            c.textureOffset.y + c.bitmapH / (float)m_TextureHeight};
        m_Renderer->m_BufferPtr->texIndex = this->m_TextureIndex;
        m_Renderer->m_BufferPtr->isText = 1.0f;
        m_Renderer->m_BufferPtr++;

        m_Renderer->m_IndexCount += 6;
        position += c.advance * size;
    }
}
