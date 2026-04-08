#include "sprite_logo.h"

#include <iostream>
#include <battery/embed.hpp>
#include <math.h>

unsigned int SpriteLogo::get_w() const {
    return texture.getSize().x;
}

unsigned int SpriteLogo::get_h() const {
    return texture.getSize().y;
}

SpriteLogo::SpriteLogo(const b::EmbedInternal::EmbeddedFile& file) {

    if (!texture.loadFromMemory(file.data(), file.size())) {
        std::cerr << "Error loading texture" << std::endl;
        return;
    }

    sprite = std::make_unique<sf::Sprite>(texture);
}

SpriteLogo::~SpriteLogo() {
    sprite.reset();
}

SpriteLogo::operator const sf::Sprite&() const {
    return *sprite;
}


void SpriteLogo::update_draw(const double fps) {
    Logo::update_draw(fps);

    sprite->setPosition({draw_x, draw_y});
}