#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <SFML/Audio.hpp>
#include <sstream>
#include <iomanip>
using namespace std;
using namespace sf;
Clock gameclock;
float dtime = 0;
float t=0.f;
int i = 0;
const float gravity = 980.0f;
const float js = 500.0f;
const float ground = 900.0f;
float v = 0.f;
bool ong = false;
void animation
(float& timer, float deltaTime, int& counter, Sprite& sprite, int frameCount, int framewidth, int frameHeight, int yoffset)
{
    timer += deltaTime;
    if (timer >= 0.17f)
        counter = (counter + 1) % frameCount;
    sprite.setTextureRect(IntRect(counter * framewidth, frameHeight, framewidth, yoffset));
}


int main()
{
    Texture death;
    death.loadFromFile("mario_death(i think).png");
    Sprite deatth;
    deatth.setTexture(death);
    Texture coin1;
    coin1.loadFromFile("coin animation.png");
    Sprite coin11;
    coin11.setTexture(coin1);
    coin11.setPosition(800, 900);
    Texture coin2;
    coin2.loadFromFile("coin animation.png");
    Sprite coin22;
    coin22.setTexture(coin2);
    coin22.setPosition(500, 850);
    Texture coin3;
    coin3.loadFromFile("coin animation.png");
    Sprite coin33;
    coin33.setTexture(coin3);
    coin33.setPosition(600, 850);

   Texture pltexture;
pltexture.loadFromFile("mariowalk(1).png");
Texture jump;
jump.loadFromFile("mario jump.png");
Sprite plsprite;
plsprite.setTexture(pltexture);

plsprite.setTextureRect(IntRect(i * 105, 0, 105, 108));
plsprite.setPosition(1, 900);

    int f = 2;
   
   
   

   

    Texture bg;
    bg.loadFromFile("background.jpg");
    Sprite bgsprite;
    bgsprite.setTexture(bg);
    bgsprite.setOrigin(bgsprite.getGlobalBounds().width / 2, bgsprite.getGlobalBounds().height / 2);
    bgsprite.setPosition(720, 450);
    bgsprite.setScale(2, 2);
    Texture assets;
    assets.loadFromFile("stageelemnts.png");
    Sprite sp;
    sp.setTexture(assets);
    sp.setOrigin(sp.getGlobalBounds().width / 2, sp.getGlobalBounds().height / 2);
    sp.setPosition(720, 700);
    sp.setScale(1, 2);
    RenderWindow window = { VideoMode(1440,900),"sfml works" };
   
    Event event;
   
    
    while (window.isOpen())
    {
        

      

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) {
                window.close();

            } 
            animation(t, dtime, i, coin11, 8, 30, 0, 24);
            animation(t, dtime, i, coin22, 8, 30, 0, 24);
            animation(t, dtime, i, coin33, 8, 30, 0, 24);
            
            dtime = gameclock.restart().asSeconds();
        
        
        if (event.type == Event::KeyReleased) {
            if (event.key.code == Keyboard::Space && ong) {
                v = -js;
                ong = false;
                plsprite.setTexture(jump);
            } 
        }
        v += gravity * dtime;
        plsprite.move(0.f, v * dtime);
          
            FloatRect b = plsprite.getGlobalBounds();
            float bottom = b.top + b.height;
            if (bottom >= ground) {
                plsprite.move(0.f, ground-bottom);
                v = 0.f;
                ong = true;
            }

        }
               
            
        if (Keyboard::isKeyPressed(Keyboard::Right)) {
            plsprite.setTexture(pltexture);
            plsprite.scale(1, 1);
             animation(t,dtime,i,plsprite,2,105,0,108 );
             
            plsprite.move(0.5, 0);

            
        }
       
        if (Keyboard::isKeyPressed(Keyboard::Left)) {
            plsprite.setTexture(pltexture);
            plsprite.scale(-1, 1);
            i++;
            i %= 3;
            plsprite.setTextureRect(IntRect(i * 105, 0, 105, 108));

            plsprite.move(-0.5, 0);
          
        }
        if (plsprite.getGlobalBounds().intersects(sp.getGlobalBounds())) {
          


        }

        else
            plsprite.setTexture(death);
        v = 0;

       

        window.clear();
        window.draw(bgsprite);
        window.draw(sp);
        window.draw(plsprite);
        window.draw(coin11);
        window.draw(coin22);
        window.draw(coin33);
        window.display();

       


        
    
    }
    return 0;
}


