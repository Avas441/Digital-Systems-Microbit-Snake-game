#include "MicroBit.h"



MicroBit uBit; // The MicroBit object

struct pixel// Create a structure for the coordinates of each pixel of the snake
{
    int x;
    int y;

};

//The following are all global variable declared outside main so that all functions within the file can access them without passing pointers or referneces

int length = 1; //Tracks how long the snake is and is intitally, set at one to represent the snake being 1 "pixel" long at the start and is a
const int MAX_LENGTH = 4; //Sets the max length the snake can grow to as set out by the docs

int score = 0; //Stores the current score of the whole game

int direction; // Stores the direction the snake is heading towards with numbers from 0-3 representing:

//direction 0 = Snake is moving right
//direction 1 = Snake is moving to the bottom
//direction 2 = Snake is moving left
//direction 3 = Snake is moving to the top


struct pixel apple; //Declares a new variable apple with the struct "pixel" and has the memebers x and y to represent the cordinates on the mcirobit
bool appleActive = false; //A simple flag that tracks if there is currently a apple on the "map"


bool gameLoop = true; //Used to set whether the game should contiune to loop

bool button_pressed = false;

bool game_paused = false;

struct pixel snake[MAX_LENGTH + 1]; // Create a snake (array) that consists of MAX_LENGTH + 1 elements

bool autoPlay = false;
//The below functions and implementation are taken from the week 7 lab exercise and is allowed under the guidance in the documentation

// Initialise the coordinates of each pixel of the snake,
// so that the head of the snake is in position (new_head.x, new_head.y)
// and the remaining co-ordinates are set to +1.
void initialize_snake(struct pixel new_head)
{
    snake[0].x = new_head.x;

    snake[0].y = new_head.y;

}

// Move the snake. Its head (element [0]) moves to the
// new coordinates (new_head.x, new_head.y)
// while pixel [i] of the snake moves to the co-ordinates that
// pixel [i-1] of the snake used to occupy.
void move_snake(struct pixel new_head)
{

    for(int i = length; i > 0; i--)
    {
        snake[i] = snake[i - 1];
    }

    snake[0].x = new_head.x;

    snake[0].y = new_head.y;
}

// Turn on pixel [0] of the snake (the head) and turn off pixel [length] of the snake,
// where the tail (the last pixel of the snake) used to be in the previous step.
void display_snake()
{
    // Move the head forward
    

    // Erase the tail
    uBit.display.image.setPixelValue(snake[length].x, snake[length].y, 0);
    
    uBit.display.image.setPixelValue(snake[0].x, snake[0].y, 15);

    uBit.sleep(500);// Wait for starting sleep_period value of 400 ms

}

void onButtonA(MicroBitEvent e) //Custom event handler that is trigered when the player presses the button "A" and is used to move the snake left relative to its current direction
{
    if(button_pressed == false) // Checks if the player has pressed a button and if false means they can change direction
    {
        switch(direction) // Switch case statment that checks "direction" and compares it to different cases and changes direction to simulate a chnage in snake movement
        {
            case 0: // - Snake is moving right 
            direction = 3; // Changes snake direction to move to the top of the screen
            break;

            case 1: // - Snake is moving to the bottom 
            direction = 0; // Changes snake direction to movve to the right
            break;

            case 2: // Snake is moving left
            direction = 1; // Changes snake direction to move to the bottom of the screen
            break; 

            case 3: // - Snake is moving to the top
            direction = 2; // Changes snake direction to move the left 
            break;
        }
    }
    button_pressed = true; // Updates the button_pressed flag to indicate that a direction change has been completed   button_pressed = true;
}

void onButtonB(MicroBitEvent e) //Custom event handler that is trigered when the player presses the button "B" and is used to move the snake left relative to its current direction
{
    if(button_pressed == false) // Checks if the player has pressed a button and if false means they can change direction
    {
        switch(direction) // Switch case statment that checks "direction" and compares it to different cases and changes direction to simulate a chnage in snake movement
        {
            case 0: // - Snake is moving right 
            direction = 1; // Changes snake direction to move to the bottom of the screen
            break;

            case 1: // - Snake is moving to the bottom 
            direction = 2; // Changes snake direction to move the left 
            break;

            case 2: // Snake is moving left
            direction = 3; // Changes snake direction to move to the top of the screen
            break; 

            case 3: // - Snake is moving to the top
            direction = 0; // Changes snake direction to move to the right`
            break;
        }
    }
    button_pressed = true; // Updates the button_pressed flag to indicate that a direction change has been completed
}
void onButtonAB(MicroBitEvent e)
{
    if(game_paused == false)
    {
        game_paused = true;
    } else{
        game_paused = false;
    }
    uBit.wait(100);
}


void onButtonLogo(MicroBitEvent e)
{

    if(autoPlay == false)
    {
        autoPlay = true;
    } else if (autoPlay == true)
    {
        autoPlay = false;
    }

}
int getPosition(int x, int y) // Custom function that takes two x and y cordinates and spits out a position between 0 and 24
{
    y = y * 5;

    int pos = x + y;

    return pos;
}

void spawnApple()// Function to spwawn a new apple onto the board
{
    /* Main flow 
    1. To get each postion of the snakes pixels
                        |
    2. Add them to an array of taken positions
                        |
    3. Add a increasing number to an array of open positions and if the number is the same as a taken position skip that element and increment the number

    */
    int openPositionsLen = 25 - length; // Number to set how many open "Pos" or elements are on the board by taking the total number of leds "25" and taking away the length of the snake
    int openPositions[openPositionsLen]; // Array to hold all open positions not taken up by the snake
    int takenPositions[length - 1]; // Array to hold all taken positions of the snake

    for(int i = 0; i < length; i++) // For loop to populate the takenPosition array with all current ocuppied positions of the snake
    {
        int x = snake[i].x;
        int y = snake[i].y;
        int pos = getPosition(x, y);
        takenPositions[i] = pos;
    }

    int openPosNumber = 0; // Whole integer to track individual open postion numbers
    int i = 0; // Index
 
    while(i < openPositionsLen) // For loop that populates the openPosition array
    {
        for(int x = 0; x < length; x++)
        {

            if(openPosNumber != takenPositions[x]) // Checks if the current openPosNumber is not inside the taken array and if false then adding it to the open array
            {
                openPositions[i] = openPosNumber;
                i++;
            } // If the openPosNumber is inside the taken array then it doesnt add it to the open array and regardless icrements openPosNumber
            openPosNumber++;
        }
    }

    int randomum = microbit_random(openPositionsLen); // Uses the microbit method random to generate a random number to find a random open position
    
    int applePos = openPositions[randomum];
    
    //converts the given position to a valid x and y cordinate

    apple.x = applePos % 5;
    apple.y = applePos / 5; 

    uBit.display.image.setPixelValue(apple.x, apple.y, 255); // Puts the apple onto the board

    appleActive = true; // Updates appleActive flag so that multiple apples are not placed at the same time
}

void scorePoint()
{
    appleActive = false;
    score++;
    if(length < MAX_LENGTH)
    {
        length++;
    }
}
int main()
{
    struct pixel snake_head; // Initialise the coordinates of the snake head

    snake_head.x = 0;
    snake_head.y = 2;

    uBit.init();// Initialise the micro:bit
    
    uBit.display.setDisplayMode(DISPLAY_MODE_GREYSCALE); // Set display mode to greyscale

    initialize_snake(snake_head); //Draws the snake at the starting cordinates

    direction = 0; //Sets the inital direction of the snake to move right 

    uBit.audio.setVolume(0);

    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_CLICK, onButtonA);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_CLICK, onButtonB);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_AB, MICROBIT_BUTTON_EVT_CLICK, onButtonAB);
    uBit.messageBus.listen(MICROBIT_ID_LOGO, MICROBIT_BUTTON_EVT_CLICK, onButtonLogo);

        while (gameLoop == true) //Establishes the main game loop
        {
            if(autoPlay == false)
            {
                while(game_paused == true)
                {
                    uBit.sleep(100);
                }

                if(appleActive == false)
                {
                    spawnApple();
                }


                uBit.serial.printf("\n Snake X = %d", snake_head.x);
                uBit.serial.printf("\n Snake y = %d", snake_head.y);

                if(snake_head.x == apple.x && snake_head.y == apple.y)
                {
                    scorePoint();
                }
                if(snake[0].x < -1 or snake[0].x > 5 or snake[0].y < -1 or snake[0].y > 5)
                {
                    uBit.audio.soundExpressions.play("sad");
                    uBit.display.scroll("Game Over :(, Final Score: ");
                    uBit.display.scroll(score);
                    gameLoop = false;
                }

                display_snake();// Print the snake

                //Sets up a event listener for button "A" and "B" and listens out for when the user clicks on the button to trigger the corresponding event handler




                //Uses the direction integer to keep the snake constally moving

                switch (direction)
                {
                case 0:
                    snake_head.x++;
                    break;
                case 1:
                    snake_head.y++;
                    break;  
                case 2:
                    snake_head.x--;
                    break;
                case 3:
                    snake_head.y--;
                    break;
                }

                
                
                // Calculate the position of each body part of the snake,
                // now that the position of its head is known.
                move_snake(snake_head);

                button_pressed = false; 
            } else
            {
                if(appleActive == false)
                {
                    spawnApple();
                }

                display_snake();// Print the snake

                int xDiff = ((apple.x) - (snake_head.x) );

                while(snake_head.x != apple.x)
                {
                    if(snake_head.x < apple.x)
                    {
                        snake_head.x++;
                    } else if(snake_head.x > apple.x)
                    {
                        snake_head.x--;
                    }

                    move_snake(snake_head);
                    display_snake();// Print the snake
                }

                int yDiff = ((apple.y) - (snake_head.y));

                while(snake_head.y != apple.y)
                {

                    if(snake_head.y < apple.y)
                    {
                        snake_head.y++;

                    } else if(snake_head.y > apple.y)
                    {
                        snake_head.y--;
                    }
                    move_snake(snake_head);
                    display_snake();// Print the snake
                }

                if(snake_head.x == apple.x && snake_head.y == apple.y)
                {
                    scorePoint();
                }

            }

        }



}