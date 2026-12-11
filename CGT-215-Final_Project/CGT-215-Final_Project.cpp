



#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <vector>
#include <SFML/Audio.hpp>



using namespace std;
using namespace sf;
using namespace sfp;



const float KB_SPEED = 0.2;

void LoadTex(Texture& tex, string filename) {
    if (!tex.loadFromFile(filename)) {
        cout << "Could not load " << filename << endl;
    }
}
bool atEdge = false;
bool byTapper = true;
bool topPos = false;
bool bottomPos = false;
long waitMS(0);
void MoveCrossbow(PhysicsSprite& crossbow, int elapsedMS) {
    if (Keyboard::isKeyPressed(Keyboard::Up) && atEdge && !topPos) {
        Vector2f newPos(crossbow.getCenter());
        newPos.y = newPos.y - 150;
        newPos.x = 750;
        crossbow.setCenter(newPos);
        atEdge = false;
        byTapper = true;
    }
    if (Keyboard::isKeyPressed(Keyboard::Down) && atEdge && !bottomPos) {
        Vector2f newPos(crossbow.getCenter());
        newPos.y = newPos.y + 150;
        newPos.x = 750;
        crossbow.setCenter(newPos);
        atEdge = false;
        byTapper = true;
    }
    if (Keyboard::isKeyPressed(Keyboard::Up) && atEdge && topPos) { // so the player can press up and go to the first bar
        Vector2f sz(crossbow.getSize());
        Vector2f newPos(crossbow.getCenter());
        newPos.y = 600 - (sz.y / 2);
        newPos.x = 750;
        crossbow.setCenter(newPos);
        atEdge = false;
        byTapper = true;
	}
	if (Keyboard::isKeyPressed(Keyboard::Down) && atEdge && bottomPos) { // so the player can press down and go to the last bar
        Vector2f sz(crossbow.getSize());
        Vector2f newPos(crossbow.getCenter());
        newPos.y = 150 - (sz.y / 2);
        newPos.x = 750;
        crossbow.setCenter(newPos);
        atEdge = false;
        byTapper = true;
    }
}

Vector2f GetTextSize(Text text) {
    FloatRect r = text.getGlobalBounds();
    return Vector2f(r.width, r.height);
}

int main()
{
    RenderWindow window(VideoMode(800, 600), "Tapper");
    World world(Vector2f(0, 0));
    int score(0);
    int lives(3); // number of lives the player has

    SoundBuffer popBuffer;
    if (!popBuffer.loadFromFile("points.ogg")) {
        cout << "coul not load points.ogg" << endl;
        exit(5);
    }
    SoundBuffer loseBuffer;
    if (!loseBuffer.loadFromFile("lose.ogg")) {
        cout << "coul not load lose.ogg" << endl;
        exit(5);
    }
	SoundBuffer glassBuffer;
    if (!glassBuffer.loadFromFile("glass.ogg")) {
        cout << "coul not load glass.ogg" << endl;
        exit(5);
	}
	Sound glassSound;
    Sound popSound;
	glassSound.setBuffer(glassBuffer);
    popSound.setBuffer(popBuffer);
    Sound loseSound;
    loseSound.setBuffer(loseBuffer);

    Music music;
    if (!music.openFromFile("Tapper_music.ogg")) {
        cout << "Failed to load circus.ogg ";
        exit(6);
    }
    music.play();

    PhysicsSprite& crossBow = *new PhysicsSprite();
    Texture cbowTex;
    Texture backgroundTex;
	Texture testTex;
    LoadTex(backgroundTex, "images/backgrd.jpg");
    LoadTex(cbowTex, "images/bartender.png");
    LoadTex(testTex, "images/emptyBeer.png");
    crossBow.setTexture(cbowTex);
    Vector2f sz = crossBow.getSize();
    crossBow.setCenter(Vector2f(750,
        600 - (sz.y / 2)));
    crossBow.setStatic(true);
    Texture arrowTex;
    LoadTex(arrowTex, "images/beer.png");
    bool drawingArrow(false);
    bool GameOver(false);

    PhysicsRectangle top;
    top.setSize(Vector2f(800, 10));
    top.setCenter(Vector2f(400, 5));
    top.setStatic(true);
    world.AddPhysicsBody(top);

    PhysicsRectangle left;
    left.setSize(Vector2f(10, 600));
    left.setCenter(Vector2f(0, 300));
    left.setStatic(true);
    world.AddPhysicsBody(left);

    PhysicsRectangle right;
    right.setSize(Vector2f(10, 600));
    right.setCenter(Vector2f(800, 300));
    right.setStatic(true);
    world.AddPhysicsBody(right);

    PhysicsRectangle background;
    background.setSize(Vector2f(800, 600));
    background.setCenter(Vector2f(400, 300));
    background.setFillColor(Color(0, 100, 0));

    PhysicsRectangle bar;
    bar.setSize(Vector2f(700, 50));
    bar.setCenter(Vector2f(350, 600));
    bar.setFillColor(Color(100, 0, 0));

    PhysicsRectangle counter;
    counter.setSize(Vector2f(700, 50));
    counter.setCenter(Vector2f(350, 450));
    counter.setFillColor(Color(100, 0, 0));

    PhysicsRectangle counter2;
    counter2.setSize(Vector2f(700, 50));
    counter2.setCenter(Vector2f(350, 300));
    counter2.setFillColor(Color(100, 0, 0));

    PhysicsRectangle counter3;
    counter3.setSize(Vector2f(700, 50));
    counter3.setCenter(Vector2f(350, 150));
    counter3.setFillColor(Color(100, 0, 0));
    Texture redTex;
    LoadTex(redTex, "images/person.png");
    PhysicsShapeList<PhysicsSprite> ducks;
    PhysicsShapeList<PhysicsSprite> arrowsList;
    PhysicsShapeList<PhysicsSprite> customers;
    PhysicsShapeList<PhysicsSprite> jocks;
    PhysicsShapeList<PhysicsSprite> patrons;
	PhysicsShapeList<PhysicsSprite> emptyBeers;
    Font fnt;
    if (!fnt.loadFromFile("arial.ttf")) {
        cout << "Could not load font." << endl;
        exit(3);
    }
    Clock clock;
    Time lastTime(clock.getElapsedTime());
    Time currentTime(lastTime);
    long duckMS(0);
    long beerMS(0);
    long customerMS(0);
    long jockMS(0);
    long patronMS(0);
    long moveMS(0);
    while ((lives > 0)) {
        if (crossBow.getCenter().y == 600 - (sz.y / 2)) {
            bottomPos = true;
        }
        else {
            bottomPos = false;
        }
        if (crossBow.getCenter().y == 150 - (sz.y / 2)) {
            topPos = true;
        }
        else {
            topPos = false;
        }
        currentTime = clock.getElapsedTime();
        Time deltaTime = currentTime - lastTime;
        long deltaMS = deltaTime.asMilliseconds();
        if (deltaMS > 9) {
            lastTime = currentTime;
            duckMS = duckMS + deltaMS;
            beerMS = beerMS + deltaMS;
            customerMS = customerMS + deltaMS;
            jockMS = jockMS + deltaMS;
            patronMS = patronMS + deltaMS;
            moveMS = moveMS + deltaMS;
            world.UpdatePhysics(deltaMS);
            MoveCrossbow(crossBow, deltaMS);
            if (moveMS >= 300) {
                moveMS = 0;
                atEdge = true;
            }
            if (Keyboard::isKeyPressed(Keyboard::Space) && beerMS >= 200 && byTapper) {
                PhysicsSprite& arrow = arrowsList.Create();
                beerMS = 0;
                Vector2f cpos = crossBow.getCenter();
                arrow.setCenter(Vector2f(cpos.x - 50, cpos.y));
                arrow.setVelocity(Vector2f(-1, 0));
                world.AddPhysicsBody(arrow);
                arrow.setTexture(arrowTex);
                Vector2f sz = arrow.getSize();
                arrow.onCollision = [&world, &arrow, &lives, &arrowsList, &left, &right, &crossBow, &score, &glassSound, &emptyBeers, &testTex](PhysicsBodyCollisionResult result) {
                    if (result.object2 == left) {
                        world.RemovePhysicsBody(result.object1);
                        arrowsList.QueueRemove(arrow);
                        lives = lives - 1;
                        glassSound.play();
                    }
                    else if (result.object2 == crossBow) {
                        arrowsList.QueueRemove(arrow);
                        world.RemovePhysicsBody(result.object1);
                        score += 20; // gain points when the arrow hits the crossbow
                    }
                    else if (result.object2 == right) {
                        world.RemovePhysicsBody(result.object1);
                        arrowsList.QueueRemove(arrow);
                    }
                    else if (result.object2 != left && result.object2 != right && result.object2 != crossBow) {
                        Vector2f arrowPos = arrow.getCenter();
                        world.RemovePhysicsBody(result.object1);
                        arrowsList.QueueRemove(arrow);
                        PhysicsSprite& emptyBeer = emptyBeers.Create();
                        emptyBeer.setTexture(testTex);
                        emptyBeer.setCenter(Vector2f(arrowPos.x + 100, arrowPos.y));
                        world.AddPhysicsBody(emptyBeer);
                        emptyBeer.setVelocity(Vector2f(0.1, 0));
                        emptyBeer.onCollision = [&world, &emptyBeer, &emptyBeers, &right](PhysicsBodyCollisionResult result) {
                            if (result.object2 == right) {
                                world.RemovePhysicsBody(result.object1);
                                emptyBeers.QueueRemove(emptyBeer);
                            }
                            };
                    }
					};
            }
            if (duckMS > 2000) { //the speed at which the ducks appear
                duckMS = 0;
                for (int i(0); i < 1; i++) { //makes the ducks appear in a line instead of all at once
                    PhysicsSprite& duck = ducks.Create();
                    duck.setTexture(redTex);
                    int x = 100 + ((700 / 5) * i);
                    Vector2f sz = duck.getSize();
                    duck.setCenter(Vector2f(x, 500 + (sz.y / 2)));
                    duck.setVelocity(Vector2f(0.3, 0));
                    Vector2f duckVelocity = Vector2f(0.3, 0);
                    world.AddPhysicsBody(duck);

                    duck.onCollision =
                        [&drawingArrow, &world, &duck, &ducks, &score, &right, &lives, &left, &arrowsList, &popSound, &crossBow, &duckVelocity, &loseSound]
                        (PhysicsBodyCollisionResult result) {
                        if (result.object2 == right) { //  ducks disappear when they reach the right side of the screen
                            ducks.QueueRemove(duck);
                            world.RemovePhysicsBody(duck);
                            lives = lives - 1; // lose an life when a duck reaches the right side of the screen
                            loseSound.play();
                        }
                        else if (result.object2 == left) { //  ducks disappear when they reach the left side of the screen
                            world.RemovePhysicsBody(duck);
                            ducks.QueueRemove(duck);
                            score += 10;
                            popSound.play();
                        }
                        }

                    ;
                }
            }
            if (customerMS > 5000) { //the speed at which the ducks appear
                customerMS = 0;
                for (int i(0); i < 1; i++) { //makes the ducks appear in a line instead of all at once
                    PhysicsSprite& customer = customers.Create();
                    customer.setTexture(redTex);
                    int x = 100 + ((700 / 5) * i);
                    Vector2f sz = customer.getSize();
                    customer.setCenter(Vector2f(x, 350 + (sz.y / 2)));
                    customer.setVelocity(Vector2f(0.3, 0));
                    world.AddPhysicsBody(customer);
                    customer.onCollision =
                        [&drawingArrow, &world, &customer, &customers, &right, &lives, &left, &arrowsList, &score, &popSound, &loseSound]
                        (PhysicsBodyCollisionResult result) {
                        if (result.object2 == right) { //  ducks disappear when they reach the right side of the screen
                            customers.QueueRemove(customer);
                            world.RemovePhysicsBody(customer);
                            lives = lives - 1; // lose an life when a duck reaches the right side of the screen 
                            loseSound.play();
                        }
                        else if (result.object2 == left) { //  ducks disappear when they reach the left side of the screen
                            world.RemovePhysicsBody(customer);
                            customers.QueueRemove(customer);
                            score += 10;
                            popSound.play();
                        }
                        }
                    ;
                }
            }
            if (jockMS > 5500) { //the speed at which the ducks appear
                jockMS = 0;
                for (int i(0); i < 1; i++) { //makes the ducks appear in a line instead of all at once
                    PhysicsSprite& jock = jocks.Create();
                    jock.setTexture(redTex);
                    int x = 100 + ((700 / 5) * i);
                    Vector2f sz = jock.getSize();
                    jock.setCenter(Vector2f(x, 200 + (sz.y / 2)));
                    jock.setVelocity(Vector2f(0.3, 0));
                    world.AddPhysicsBody(jock);
                    jock.onCollision =
                        [&drawingArrow, &world, &jock, &jocks, &right, &lives, &left, &arrowsList, &score, &popSound, &loseSound]
                        (PhysicsBodyCollisionResult result) {
                        if (result.object2 == right) { //  ducks disappear when they reach the right side of the screen
                            jocks.QueueRemove(jock);
                            world.RemovePhysicsBody(jock);
                            lives = lives - 1; // lose an arrow when a duck reaches the right side of the screen 
                            loseSound.play();
                        }
                        else if (result.object2 == left) { //  ducks disappear when they reach the left side of the screen
                            world.RemovePhysicsBody(jock);
                            jocks.QueueRemove(jock);
                            score += 10;
                            popSound.play();
                        }
                        }
                    ;
                }
            }
            if (patronMS > 3000) { //the speed at which the ducks appear
                patronMS = 0;
                for (int i(0); i < 1; i++) { //makes the ducks appear in a line instead of all at once
                    PhysicsSprite& patron = patrons.Create();
                    patron.setTexture(redTex);
                    int x = 100 + ((700 / 5) * i);
                    Vector2f sz = patron.getSize();
                    patron.setCenter(Vector2f(x, 50 + (sz.y / 2)));
                    patron.setVelocity(Vector2f(0.3, 0));
                    world.AddPhysicsBody(patron);
                    patron.onCollision =
                        [&drawingArrow, &world, &patron, &patrons, &right, &lives, &left, &arrowsList, &score, &popSound, &loseSound]
                        (PhysicsBodyCollisionResult result) {
                        if (result.object2 == right) { //  ducks disappear when they reach the right side of the screen
                            patrons.QueueRemove(patron);
                            world.RemovePhysicsBody(patron);
                            lives = lives - 1; // lose an life when a duck reaches the right side of the screen 
                            loseSound.play();
                        }
                        else if (result.object2 == left) { //  ducks disappear when they reach the left side of the screen
                            world.RemovePhysicsBody(patron);
                            patrons.QueueRemove(patron);
                            score += 10;
                            popSound.play();
                        }
                        }
                    ;
                }
            }



            window.clear(Color(0, 0, 0));
            window.draw(background);
            ducks.DoRemovals();
            for (PhysicsShape& duck : ducks) {
                window.draw((PhysicsSprite&)duck);
            }
            for (PhysicsShape& customer : customers) {
                window.draw((PhysicsSprite&)customer);
            }
            for (PhysicsShape& jock : jocks) {
                window.draw((PhysicsSprite&)jock);
            }
            for (PhysicsShape& patron : patrons) {
                window.draw((PhysicsSprite&)patron);
            }
            window.draw(bar);
            window.draw(counter);
            window.draw(counter2);
            window.draw(counter3);
            for (PhysicsShape& arrow : arrowsList) {
                window.draw((PhysicsSprite&)arrow);
            }
            for (PhysicsShape& emptyBeer : emptyBeers) {
                window.draw((PhysicsSprite&)emptyBeer);
            }
            patrons.DoRemovals();
            jocks.DoRemovals();
            customers.DoRemovals();
			emptyBeers.DoRemovals();
            window.draw(crossBow);
            Text scoreText;
            window.draw(left);
            scoreText.setString(to_string(score));
            scoreText.setFont(fnt);
            scoreText.setPosition(Vector2f(790 - GetTextSize(scoreText).x, 550));
            window.draw(scoreText);
            Text arrowCountText;
            arrowCountText.setString(to_string(lives));
            arrowCountText.setFont(fnt);
            arrowCountText.setPosition(Vector2f(20 - GetTextSize(arrowCountText).x, 550));
            window.draw(arrowCountText);
            arrowsList.DoRemovals();
            //world.VisualizeAllBounds(window);
            window.display();
        }
    }
    window.display(); // this is needed to see the last frame
    Text gameOverText;
    gameOverText.setString("GAME OVER");
    gameOverText.setFont(fnt);
    sz = GetTextSize(gameOverText);
    gameOverText.setPosition(400 - (sz.x / 2), 300 - (sz.y / 2));
    window.draw(gameOverText);
    window.display();
    while (true) {
        if (Keyboard::isKeyPressed(Keyboard::Space)) { //used to exit the game after game over
            exit(0);
        }
    }

}