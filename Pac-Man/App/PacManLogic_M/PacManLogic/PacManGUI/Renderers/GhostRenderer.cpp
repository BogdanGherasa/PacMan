#include "GhostRenderer.h"
void GhostRenderer::drawGhost(sf::RenderWindow& w,PacMan::Position p,int width,sf::Color color){
    float x=(static_cast<float>(w.getSize().x)-width*50.f)/2.f+p.x*50.f+5.f,y=105.f+p.y*50.f;
    auto circle=[&](float r,float dx,float dy,sf::Color c){sf::CircleShape s(r,40);s.setPosition({x+dx,y+dy});s.setFillColor(c);w.draw(s);};
    for(int i=0;i<3;++i)circle(7.f,i*13.f,31.f,color);
    circle(20.f,0,0,color);
    sf::RectangleShape body({40.f,22.f});body.setPosition({x,y+18.f});body.setFillColor(color);w.draw(body);
    circle(7.f,7,12,sf::Color::White);circle(7.f,23,12,sf::Color::White);
    circle(3.f,12,17,sf::Color::Blue);circle(3.f,28,17,sf::Color::Blue);
}
