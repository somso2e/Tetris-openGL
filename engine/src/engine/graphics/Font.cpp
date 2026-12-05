#include "Font.hpp"

#include <freetype2/ft2build.h>
#include <glad/glad.h>
#include <glm/glm.hpp>

#include <vector>
#include FT_FREETYPE_H

namespace engine {

Font::Font(Renderer *renderer)
    : renderer_(renderer) {
}

void Font::init(const std::string &path, int height) {
    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {
        // log("[ERROR](Text) Could not init FreeType Library");
    }
    FT_Face face;
    if (FT_New_Face(ft, path.c_str(), 0, &face)) {
        // log("[ERROR](Text) Failed to load font");
    }

    FT_Set_Pixel_Sizes(face, 0, height);
    FT_GlyphSlot g = face->glyph;

    // unsigned int roww = 0;
    unsigned int rowh = 0;

    unsigned int rowWidth = 0;
    unsigned int rowHeight = 0;

    memset(characters_, 0, sizeof characters_);

    for (int i = 32; i < 128; i++) {
        if (FT_Load_Char(face, i, FT_LOAD_RENDER)) {
            // log("[WARNING](Text)Loading character" + std::string(1, i) +
            //     " failed");
            continue;
        }
        rowWidth += g->bitmap.width + 1;
        rowHeight = std::max(rowHeight, g->bitmap.rows);

        if (rowWidth + g->bitmap.width + 1 >= renderer_->maxWidth_) {
            textureWidth_ = std::max(textureWidth_, rowWidth);
            textureHeight_ += rowWidth;
            rowWidth = 0;
            rowHeight = 0;
        }
    }

    textureWidth_ = std::max(textureWidth_, rowWidth);
    textureHeight_ += rowHeight;

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    GLuint textureID;
    glCreateTextures(GL_TEXTURE_2D, 1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, textureWidth_, textureHeight_, 0,
                 GL_RED, GL_UNSIGNED_BYTE, 0);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int offsetX = 0;
    int offsetY = 0;

    rowh = 0;

    for (int i = 32; i < 128; i++) {
        if (FT_Load_Char(face, i, FT_LOAD_RENDER)) {
            //log("Loading character" << i << "failed!")
            continue;
        }
        if (offsetX + g->bitmap.width + 1 >= renderer_->maxWidth_) {
            offsetY += rowh;
            rowh = 0;
            offsetX = 0;
        }
        glTexSubImage2D(GL_TEXTURE_2D, 0, offsetX, offsetY, g->bitmap.width,
                        g->bitmap.rows, GL_RED, GL_UNSIGNED_BYTE,
                        g->bitmap.buffer);
        characters_[i].advance.x = (float)(g->advance.x >> 6);
        characters_[i].advance.y = (float)(g->advance.y >> 6);

        characters_[i].bitmapW = (float)g->bitmap.width;
        characters_[i].bitmapH = (float)g->bitmap.rows;

        characters_[i].bitmapL = (float)g->bitmap_left;
        characters_[i].bitmapT = (float)g->bitmap_top;

        characters_[i].textureOffset.x = offsetX / (float)textureWidth_;
        characters_[i].textureOffset.y = offsetY / (float)textureHeight_;

        rowh = std::max(rowh, g->bitmap.rows);
        offsetX += g->bitmap.width + 1;

        // get the maximum height of all characters
        height_ = std::max(height_, (float)g->bitmap.rows);
    }

    characters_[' '].advance.x /= 2;

    glGenerateMipmap(GL_TEXTURE_2D);

    this->textureIndex_ = (float)renderer_->textureSlotIndex_;
    renderer_->textureSlots_[renderer_->textureSlotIndex_] = textureID;
    renderer_->textureSlotIndex_++;
}

void Font::write(const std::string &text, glm::vec2 position, glm::vec2 size,
                 const glm::vec4 &color,
                 HorizontalAlignment horizontalAlignment,
                 VerticalAlignment verticalAlignment) {
    size /= glm::vec2(height_);

    float maxTop = 0.0f, maxH = 0.0f;
    // Get the length of each line seperated by a "\n" for horizontal alignment
    std::vector<float> linesLength = {0.0f};

    for (const auto &i : text) {
        if (i == '\n') {
            linesLength.push_back(0.0f);
            continue;
        }
        auto &c = characters_[(int)i];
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
        if (renderer_->indexCount_ >= renderer_->MAX_INDEX_COUNT ||
            renderer_->textureSlotIndex_ > 31) {
            renderer_->endBatch();
            renderer_->flush();
            renderer_->beginBatch();
        }
        auto &c = characters_[i];
        auto x = position.x + c.bitmapL * size.x;
        auto y = position.y + (maxH - c.bitmapT) * size.y;

        renderer_->bufferPtr_->position = {x, y};
        renderer_->bufferPtr_->color = color;
        renderer_->bufferPtr_->texCoords = {c.textureOffset.x,
                                            c.textureOffset.y};
        renderer_->bufferPtr_->texIndex = this->textureIndex_;
        renderer_->bufferPtr_->isText = 1.0f;
        renderer_->bufferPtr_++;

        renderer_->bufferPtr_->position = {x + c.bitmapW * size.x, y};
        renderer_->bufferPtr_->color = color;
        renderer_->bufferPtr_->texCoords = {
            c.textureOffset.x + c.bitmapW / (float)textureWidth_,
            c.textureOffset.y};
        renderer_->bufferPtr_->texIndex = this->textureIndex_;
        renderer_->bufferPtr_->isText = 1.0f;
        renderer_->bufferPtr_++;

        renderer_->bufferPtr_->position = {x + c.bitmapW * size.x,
                                           y + c.bitmapH * size.y};
        renderer_->bufferPtr_->color = color;
        renderer_->bufferPtr_->texCoords = {
            c.textureOffset.x + c.bitmapW / (float)textureWidth_,
            c.textureOffset.y + c.bitmapH / (float)textureHeight_};
        renderer_->bufferPtr_->texIndex = this->textureIndex_;
        renderer_->bufferPtr_->isText = 1.0f;
        renderer_->bufferPtr_++;

        renderer_->bufferPtr_->position = {x, y + c.bitmapH * size.y};
        renderer_->bufferPtr_->color = color;
        renderer_->bufferPtr_->texCoords = {
            c.textureOffset.x,
            c.textureOffset.y + c.bitmapH / (float)textureHeight_};
        renderer_->bufferPtr_->texIndex = this->textureIndex_;
        renderer_->bufferPtr_->isText = 1.0f;
        renderer_->bufferPtr_++;

        renderer_->indexCount_ += 6;
        position += c.advance * size;
    }
}

Renderer *Font::renderer() const {
    return renderer_;
}

}  // namespace engine
