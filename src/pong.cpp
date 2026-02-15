#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;
using namespace sf;

int main(){
  const int width = 1400;
  const int height = 900;

  RenderWindow window(VideoMode(width, height), "SFML PONG");
  window.setFramerateLimit(60);

  //Player 1(Left Paddle)
  RectangleShape leftpaddle(Vector2f(20.f, 100.f));
  leftpaddle.setFillColor(Color::White);
  leftpaddle.setPosition(50.f, 250.f);

  //Player 2(Right Paddle)
  RectangleShape rightpaddle(Vector2f(20.f, 100.f));
  rightpaddle.setFillColor(Color::White);
  rightpaddle.setPosition(width - 70.f, 250.f);

  //Ball
  CircleShape ball(10.f);
  ball.setFillColor(Color::Red);
  ball.setPosition(width / 2.f - ball.getRadius(), height / 2.f - ball.getRadius());

  //Ball Physics
  float ballspeedX = 6.0f;
  float ballspeedY = 6.0f;

  //Load Font
  Font font;
  if(!font.loadFromFile("assets/OldbitzDemo-8OmwJ.ttf")) return 1;

  //Score Check
  int scoreleft = 0;
  int scoreright = 0;
  Text scoretext;
  scoretext.setFont(font);
  scoretext.setCharacterSize(48);
  scoretext.setFillColor(Color::White);
  scoretext.setPosition(657.5f, 20.f);
  scoretext.setString("0 : 0");

  //Middle Line
  RectangleShape midline(Vector2f(5.f, height));
  midline.setPosition(width / 2.f - 2.5f, 0);
  midline.setFillColor(Color(50, 50, 50));
  

  //GAME LOOP
  while(window.isOpen()){
  	Event event;
  	while(window.pollEvent(event)){
  	  if(event.type == Event::Closed) window.close();
  	  if(event.type == Event::KeyPressed && event.key.code == Keyboard::Escape) window.close();
  	}

  	//Player 1 Movements
  	if(Keyboard::isKeyPressed(Keyboard::W) && leftpaddle.getPosition().y > 0) leftpaddle.move(0.f, -8.f);
  	if(Keyboard::isKeyPressed(Keyboard::S) && leftpaddle.getPosition().y < height - leftpaddle.getSize().y) leftpaddle.move(0.f, 8.f);

  	//Player 2 Movements
  	if(Keyboard::isKeyPressed(Keyboard::Up) && rightpaddle.getPosition().y > 0) rightpaddle.move(0.f, -8.f);
  	if(Keyboard::isKeyPressed(Keyboard::Down) && rightpaddle.getPosition().y < height - rightpaddle.getSize().y) rightpaddle.move(0.f, 8.f);

    // Ball Movement
  	ball.move(ballspeedX, ballspeedY);

  	//Wall Bouncing
  	float balldiam = ball.getRadius() * 2.f;
  	if(ball.getPosition().y <= 0 || ball.getPosition().y + balldiam >= height){
  	  ballspeedY = -ballspeedY;
  	}

  	//Left Paddle Collision Check
  	if(ball.getGlobalBounds().intersects(leftpaddle.getGlobalBounds()) && ballspeedX < 0){
  	  ballspeedX = abs(ballspeedX);
  	  ball.setPosition(leftpaddle.getPosition().x + balldiam, ball.getPosition().y);
  	}

  	//Right Paddle Collision Check
  	if(ball.getGlobalBounds().intersects(rightpaddle.getGlobalBounds()) && ballspeedX > 0){
  	  ballspeedX = -abs(ballspeedX);
  	  ball.setPosition(rightpaddle.getPosition().x - balldiam, ball.getPosition().y);
  	}

  	//Scoring
  	//Left Side Score Check
  	if(ball.getPosition().x < 0){
  	  scoreright++;
  	  ball.setPosition(width / 2.f - ball.getRadius(), height / 2.f - ball.getRadius());
  	  ballspeedX = (ballspeedX > 0 ? 6.f : -6.f);
  	  ballspeedY = 6.f;
  	}

  	//Right Side Score Check
  	if(ball.getPosition().x > width){
  	  scoreleft++; 
  	  ball.setPosition(width / 2.f - ball.getRadius(), height / 2.f - ball.getRadius());
  	  ballspeedX = (ballspeedX > 0 ? 6.f : -6.f);
  	  ballspeedY = 6.f;
  	}

  	//Update Score
  	scoretext.setString(to_string(scoreleft) + " : " + to_string(scoreright));
  	
    //Draw
    window.clear(Color::Black);
  
    window.draw(midline);

    window.draw(leftpaddle);
    window.draw(rightpaddle);
    window.draw(ball);
    window.draw(scoretext);
    window.display();
    }
  return 0;
}
