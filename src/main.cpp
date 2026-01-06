#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>

bool circleRectCollision(sf::Vector2f circleCenter, float radius, sf::FloatRect rect)
{
    float closestX = std::max(rect.left, std::min(circleCenter.x, rect.left + rect.width));
    float closestY = std::max(rect.top,  std::min(circleCenter.y, rect.top + rect.height));

    float dx = circleCenter.x - closestX;
    float dy = circleCenter.y - closestY;

    return (dx * dx + dy * dy) < (radius * radius);
}


int main()
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // ---------------- Window ----------------
    sf::RenderWindow window(sf::VideoMode(800, 600), "Flappy Bird");
    window.setFramerateLimit(60);

    // ---------------- Bird (Face Sprite) ----------------
sf::Texture faceTexture;
if (!faceTexture.loadFromFile("bin/face.png"))
{
    std::cout << "Failed to load face.png\n";
}

sf::Sprite bird;
bird.setTexture(faceTexture);
bird.setScale(0.07f, 0.07f);   // resize if too big/small
bird.setOrigin(
    faceTexture.getSize().x / 2.f,
    faceTexture.getSize().y / 2.f
);
bird.setPosition(200.f, 300.f);

float birdRadius = 20.f;   // tweak if needed (18–22 works well)

    float shakeTime = 0.f;
const float shakeDuration = 0.25f;
const float shakeStrength = 6.f;




    float velocity = 0.f;
    const float gravity = 0.5f;
    const float jumpStrength = -8.f;

    float rotation = 0.f;
    const float maxUpRotation = -25.f;
    const float maxDownRotation = 90.f;

    // ---------------- Pipes ----------------
    float pipeSpeed = 3.f;
    const float pipeGap = 200.f;
    const float pipeWidth = 60.f;

    const float speedIncrease = 0.3f;   // how much speed increases
const int scoreStep = 5;            // increase difficulty every 5 points


    float pipeX = 800.f;
    float pipeTopHeight = 150.f + (std::rand() % 200);
    bool passedPipe = false;

    // ---------------- Pipe Textures ----------------
sf::Texture pipeTopTexture;
sf::Texture pipeBottomTexture;

if (!pipeTopTexture.loadFromFile("bin/pipe_top.png"))
    std::cout << "Failed to load pipe_top.png\n";

if (!pipeBottomTexture.loadFromFile("bin/pipe_bottom.png"))
    std::cout << "Failed to load pipe_bottom.png\n";

sf::Sprite pipeTop;
sf::Sprite pipeBottom;

pipeTop.setTexture(pipeTopTexture);
pipeBottom.setTexture(pipeBottomTexture);


    // ---------------- Ground ----------------
    const float groundHeight = 40.f;
    float groundSpeed = 3.f;

    sf::RectangleShape ground1({800.f, groundHeight});
    sf::RectangleShape ground2({800.f, groundHeight});

    ground1.setFillColor(sf::Color(200, 180, 100));
    ground2.setFillColor(sf::Color(200, 180, 100));

    ground1.setPosition(0.f, 600.f - groundHeight);
    ground2.setPosition(800.f, 600.f - groundHeight);

    // ---------------- Clouds (Parallax Background) ----------------
    const float cloudSpeed = 1.0f;

    sf::RectangleShape cloud1(sf::Vector2f(200.f, 60.f));
    sf::RectangleShape cloud2(sf::Vector2f(250.f, 70.f));

    cloud1.setFillColor(sf::Color(255, 255, 255, 180));
    cloud2.setFillColor(sf::Color(255, 255, 255, 180));

    cloud1.setPosition(100.f, 100.f);
    cloud2.setPosition(500.f, 160.f);


    // ---------------- Font ----------------
    sf::Font font;
    if (!font.loadFromFile("bin/arial.ttf"))
    {
        std::cout << "Failed to load arial.ttf\n";
    }

    // ---------------- Sounds ----------------
    sf::SoundBuffer jumpBuffer, hitBuffer;

    if (!jumpBuffer.loadFromFile("bin/jump.wav"))
        std::cout << "Failed to load jump.wav\n";

    if (!hitBuffer.loadFromFile("bin/hit.wav"))
        std::cout << "Failed to load hit.wav\n";

    sf::Sound jumpSound(jumpBuffer);
    sf::Sound hitSound(hitBuffer);

    jumpSound.setVolume(60.f);
    hitSound.setVolume(70.f);

    // ---------------- Background Music (IMPORTANT) ----------------
    sf::Music bgMusic;
    if (!bgMusic.openFromFile("bin/music.wav"))
    {
        std::cout << "Failed to load music.wav\n";
    }
    bgMusic.setLoop(true);
    bgMusic.setVolume(40.f);
    bgMusic.play();   // PLAY ONCE — NEVER TOUCH AGAIN

    // ---------------- Text ----------------
    int score = 0;
    int highScore = 0;

// Load high score from file
std::ifstream inFile("bin/highscore.txt");
if (inFile.is_open())
{
    inFile >> highScore;
    inFile.close();
}


    sf::Text scoreText("Score: 0", font, 32);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(20.f, 20.f);

    sf::Text gameOverText("GAME OVER\nPress R to Restart", font, 36);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(220.f, 250.f);

    sf::Text pauseText("PAUSED\nPress P to Resume", font, 36);
pauseText.setFillColor(sf::Color::White);
pauseText.setPosition(220.f, 250.f);

sf::Text menuTitle("FLAPPY BIRD", font, 48);
menuTitle.setFillColor(sf::Color::White);
menuTitle.setPosition(220.f, 150.f);

sf::Text menuText("Press SPACE to Start", font, 28);
menuText.setFillColor(sf::Color::White);
menuText.setPosition(250.f, 260.f);



    bool gameOver = false;
    bool paused = false;
    bool inMenu = true;



    // ---------------- Game Loop ----------------
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            // Start game from menu
if (inMenu &&
    event.type == sf::Event::KeyPressed &&
    event.key.code == sf::Keyboard::Space)
{
    inMenu = false;
}

// Jump during gameplay
else if (!inMenu && !gameOver && !paused &&
         event.type == sf::Event::KeyPressed &&
         event.key.code == sf::Keyboard::Space)
{
    velocity = jumpStrength;
    rotation = maxUpRotation;
    jumpSound.play();
}


            if (!gameOver &&
        event.type == sf::Event::KeyPressed &&
        event.key.code == sf::Keyboard::P)
    {
        paused = !paused;

        if (paused)
            bgMusic.pause();
        else
            bgMusic.play();
    }

            if (gameOver &&
                event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::R)
            {
                bird.setPosition(200.f, 300.f);
                velocity = 0.f;
                rotation = 0.f;
                pipeX = 800.f;
                pipeTopHeight = 150.f + (std::rand() % 200);
                score = 0;
                passedPipe = false;

                pipeSpeed = 3.f;
                groundSpeed = 3.f;

                
                gameOver = false;
            }
        }

        if (!inMenu && !gameOver && !paused)
        {
            // Bird physics
            velocity += gravity;
            bird.move(0.f, velocity);

            if (rotation < maxDownRotation)
                rotation += 2.f;

            bird.setRotation(rotation);

            // Pipes
            pipeX -= pipeSpeed;

            if (pipeX < -pipeWidth)
            {
                pipeX = 800.f;
                pipeTopHeight = 150.f + (std::rand() % 200);
                passedPipe = false;
            }

            float scaleX = pipeWidth / pipeTopTexture.getSize().x;

pipeTop.setScale(scaleX,
    pipeTopHeight / pipeTopTexture.getSize().y);

pipeBottom.setScale(scaleX,
    (600.f - pipeTopHeight - pipeGap) / pipeBottomTexture.getSize().y);

pipeTop.setPosition(pipeX, 0.f);
pipeBottom.setPosition(pipeX, pipeTopHeight + pipeGap);


            pipeTop.setPosition(pipeX, 0.f);
            pipeBottom.setPosition(pipeX, pipeTopHeight + pipeGap);

            // Ground scroll
            ground1.move(-groundSpeed, 0.f);
            ground2.move(-groundSpeed, 0.f);

            if (ground1.getPosition().x <= -800.f)
                ground1.setPosition(800.f, 600.f - groundHeight);

            if (ground2.getPosition().x <= -800.f)
                ground2.setPosition(800.f, 600.f - groundHeight);

            // Clouds scrolling
            cloud1.move(-cloudSpeed, 0.f);
            cloud2.move(-cloudSpeed * 0.8f, 0.f);

            if (cloud1.getPosition().x < -250.f)
            cloud1.setPosition(800.f, cloud1.getPosition().y);

            if (cloud2.getPosition().x < -300.f)
            cloud2.setPosition(800.f, cloud2.getPosition().y);


            // Collision
          sf::Vector2f birdCenter = bird.getPosition();

if (circleRectCollision(birdCenter, birdRadius, pipeTop.getGlobalBounds()) ||
    circleRectCollision(birdCenter, birdRadius, pipeBottom.getGlobalBounds()) ||
    bird.getPosition().y < 0 ||
    bird.getPosition().y > 560)
{
    gameOver = true;
    hitSound.play();
    shakeTime = shakeDuration;


    if (score > highScore)
    {
        highScore = score;
        std::ofstream outFile("bin/highscore.txt");
        outFile << highScore;
        outFile.close();
    }
}


            // Score
            if (!passedPipe && pipeX + pipeWidth < bird.getPosition().x)
{
    score++;
    passedPipe = true;

    // 🔥 Difficulty scaling
    if (score % scoreStep == 0)
    {
        pipeSpeed += speedIncrease;
        groundSpeed += speedIncrease;
    }
}

        }

        scoreText.setString(
    "Score: " + std::to_string(score) +
    "\nHigh Score: " + std::to_string(highScore)
);


        // ---------------- Render ----------------
        window.clear(sf::Color(135, 206, 235));

sf::View view = window.getDefaultView();

if (shakeTime > 0.f)
{
    float offsetX = (std::rand() % 100 / 100.f - 0.5f) * shakeStrength;
    float offsetY = (std::rand() % 100 / 100.f - 0.5f) * shakeStrength;

    view.move(offsetX, offsetY);
    shakeTime -= 1.f / 60.f;
}

window.setView(view);


        window.draw(cloud1);
        window.draw(cloud2);

        window.draw(pipeTop);
        window.draw(pipeBottom);
        window.draw(ground1);
        window.draw(ground2);
        window.draw(bird);
        window.draw(scoreText);

        if (paused && !gameOver && !inMenu)
    window.draw(pauseText);

      if (inMenu)
{
    window.draw(menuTitle);
    window.draw(menuText);
}


        if (gameOver)
            window.draw(gameOverText);

        window.setView(window.getDefaultView());


        window.display();
    }

    return 0;
}



