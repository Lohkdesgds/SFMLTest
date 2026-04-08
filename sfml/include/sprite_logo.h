#pragma once

#include "logo.h"
#include <SFML/Graphics.hpp>
#include <battery/embed.hpp>
#include <math.h>
#include <memory>

class SpriteLogo : public Logo {
    sf::Texture texture;
    std::unique_ptr<sf::Sprite> sprite;

    unsigned int get_w() const;
    unsigned int get_h() const;
public:
    SpriteLogo(const b::EmbedInternal::EmbeddedFile& file);
    virtual ~SpriteLogo();

    operator const sf::Sprite&() const;

    void update_draw(const double fps) override;
};