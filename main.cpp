#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream> 
#include <cmath>
#include <sstream>

using namespace std;
int main() {
    sf::RenderWindow window(sf::VideoMode(800,600), "fanwellgame");
    window.setFramerateLimit(60);
//player
    sf::CircleShape player(20.f);
    player.setFillColor(sf::Color::Blue);
    player.setPosition(200.f, 100.f);
float playerspeed=220.f;
    
    //enemy
    sf::CircleShape enemy(20.f);
    enemy.setFillColor(sf::Color::Green);
    enemy.setPosition(400.f, 300.f);
float enemyspeed=180.f;

//score
sf::Font font;
font.loadFromFile("Roboto-Regular.ttf");
sf::Text scoretext;
scoretext.setFont(font);
scoretext.setCharacterSize(24);
scoretext.setFillColor(sf::Color::Yellow);
scoretext.setPosition(10.f, 10.f);
//gameover text
sf::Text gameovertext;
gameovertext.setFont(font);
gameovertext.setCharacterSize(24);
gameovertext.setFillColor(sf::Color::Green);
gameovertext.setString("Game over!\n Press R to restart");
gameovertext.setPosition(400.f,300.f);

bool gameover=false;
sf::Clock clock;
float score = 0.f;
    while (window.isOpen()) {

        float dt = clock.restart().asSeconds();
        score+=dt;
        sf::Event event;
        while(window.pollEvent(event)) {
if (event.type==sf::Event::Closed)
window.close();
if (sf::Keyboard::isKeyPressed (sf::Keyboard::Escape))
window.close();

        }
        if(!gameover) {
            //plaer movement
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
        player.move(0.f, -playerspeed *dt);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        player.move(0.f, playerspeed*dt);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        player.move(playerspeed*dt, 0.f);
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        player.move(-playerspeed*dt, 0.f);


        //enemy movement
        sf::Vector2f playerpos = player.getPosition();
        sf::Vector2f enemyposition = enemy.getPosition();
        sf::Vector2f direction = playerpos-enemyposition;
        float length=sqrt(direction.x*direction.x + direction.y*direction.y);
        if(length !=0) {
            direction.x/=length;
            direction.y/=length;
        }
        enemy.move(direction.x *enemyspeed*dt, direction.y *enemyspeed*dt); 
        //collision
    sf::Vector2f playerpoz=player.getPosition() + sf::Vector2f(player.getRadius() , player.getRadius());
    sf::Vector2f enemypos=enemy.getPosition() + sf::Vector2f(enemy.getRadius(), enemy.getRadius());  
    sf::Vector2f diff =playerpoz-enemypos;
    float distance=sqrt(diff.x*diff.x + diff.y*diff.y);
    if(distance < player.getRadius() + enemy.getRadius()) {
    gameover = true;
}

    ///score
stringstream sko;
sko<< "Score: " << (int)score;
scoretext.setString(sko.str());
        }
        if ( gameover && sf::Keyboard::isKeyPressed(sf::Keyboard::R)){
            gameover=false;
            score=0.f;
          enemy.setPosition(400.f, 300.f); 
          player.setPosition(200.f, 100.f); 
        }
       
window.clear(sf::Color::Black);
window.draw(player);
window.draw(enemy);
if(gameover)
    window.draw(gameovertext);
window.draw(scoretext);
window.display();
} 

}