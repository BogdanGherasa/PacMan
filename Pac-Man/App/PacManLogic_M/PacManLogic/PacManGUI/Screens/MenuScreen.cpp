#include "MenuScreen.h"
#include <cmath>
namespace {void center(sf::Text& t,float x,float y){auto b=t.getLocalBounds();t.setOrigin({b.position.x+b.size.x/2,b.position.y+b.size.y/2});t.setPosition({x,y});}}
MenuScreen::MenuScreen(const sf::Font& f,float width):title(f,"PAC-MAN",48),startText(f,"START GAME",26),quitText(f,"QUIT",26),startButton({240.f,60.f}),quitButton({240.f,60.f}),pacman(35.f,60){
 title.setFillColor(sf::Color::Yellow);title.setStyle(sf::Text::Bold);center(title,width/2,120);
 startButton.setPosition({width/2-120,260});startButton.setFillColor(sf::Color(255,215,0));startText.setFillColor(sf::Color::Black);center(startText,width/2,290);
 quitButton.setPosition({width/2-120,350});quitButton.setFillColor(sf::Color(70,70,90));center(quitText,width/2,380);
 pacman.setPosition({width/2-35,165});pacman.setFillColor(sf::Color::Yellow);mouth.setPointCount(3);mouth.setPosition(pacman.getPosition());mouth.setFillColor(sf::Color(10,10,35));
}
MenuScreen::Action MenuScreen::click(sf::Vector2f p) const {if(startButton.getGlobalBounds().contains(p))return Action::Start;if(quitButton.getGlobalBounds().contains(p))return Action::Quit;return Action::None;}
void MenuScreen::draw(sf::RenderWindow& w){w.clear(sf::Color(10,10,35));float o=3.f+(std::sin(clock.getElapsedTime().asSeconds()*6.f)+1.f)*11.5f;mouth.setPoint(0,{35,35});mouth.setPoint(1,{70,35-o});mouth.setPoint(2,{70,35+o});w.draw(title);w.draw(pacman);w.draw(mouth);w.draw(startButton);w.draw(startText);w.draw(quitButton);w.draw(quitText);}
