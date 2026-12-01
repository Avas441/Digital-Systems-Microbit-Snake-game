# Snake game

Notes for all the functions and variables used and written for digital systems - Microbit snake game coursework.

### Restrictions
Restrictions set by brief:
- No other objects, methods or classes other than the mcirobit should be defined or used for the main program requirments
- Strcily no use of pointers or derefernecing
- As per the recomendation from the brief and the restriction of not using pointer's all variables that are used by functions should be set to a global scope

## Global variables

### Pixel structure
```C
struct pixel // Structure given in week 7 practical session to contain the X  and Y cordinates of any activate pixel on screen.
{
    // Members field X and Y set to be whole inetger values to represent the 2 dimension's of the Microbit Display
    int x;
    int y;
//Used to track the location of any part of the snakes body or an apple
};
```

### Main Game variables
```c
bool gameLoop = true; // Used to store the state of the game and used to establish the main loop

bool appleActive = false; // Tracks weather a apple is currently activate on the board and is set to false by default

int score = 0; // Value that tracks the players score and is icremented everytime the snake eats a "apple"

int sleep_period = 400; // Used to stores how fast the game progresses by pausing the game for a certai number of milliseonds

int sleep_reduction = 25; // Reduces the amount of time the screen stays static leading to a faster loop

int sleep_max = 300; // A hard limit that that dictates how quickly the game can update
```

### Control vairables
```c
int direction; // Tracks what direction the snake is moving towards through the use of number 0 - 3 representing:
/*
0 - Snake is moving right 
1 - Snake is moving to the bottom 
2 - Snake is moving left
3 - Snake is moving to the top
*/
bool button_pressed = false; // Used to track weather a button has been pressed and is used to ensure that a user cannot rapidly press a button
```
### Snake variables

```c

int length = 1; // Tracks the intial length of the snake

const int MAX_LENGTH = 4; // Constant value that dictates the max length the snake can grow to

struct pixel snake[MAX_LENGTH]; // Creates a empty array to store each pixel of the snake that consists of the value MAX_LENGTH with the defualt being "4" 

```

## Functions

### Initilisation functions
```c
// Function used to spawn in the first pixel of the snake on the board 
// Source - Function given in week 7 practial lab and allowed under brief requiemnt of only using materials covered within lecutures and labs
void initialize_snake(struct pixel new_head)
{
    snake[0] = new_head; // Sets the X and Y cordintaes of the snakes head to a "spawn" location

}
```
### Moving and controller functions
#### Main moving function
```c
// Function used to move the individual pixels comprising its body though movin the value x and y value of the snake head to update each pixel
// Source - Function given in week 7 practial lab and allowed under brief requiemnt of only using materials covered within lecutures and labs
void move_snake(struct pixel new_head)// Takes 1 argumment "new_head" that is the new x and y postion of the snakes head
{
    int i; // Delcares a index integer to loop through the snake array

    for (i = length; i > 0; i--) // For loop that updates each pixel of the snakes body and loops for how many times length is and goes from the furthes element until i reachs 
        snake[i] = snake[i - 1]; // Updates each pixel

    snake[0] = new_head; // Sets the new postion of the snakes head
}
```
#### Event handler for Button A
```c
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
            direction = 0; // Changes snake direction to move to the right
            break;

            case 2: // Snake is moving left
            direction = 1; // Changes snake direction to move to the bottom of the screen
            break; 

            case 3: // - Snake is moving to the top
            direction = 2; // Changes snake direction to move the left 
            break;
        }
    }
    button_pressed = true; // Updates the button_pressed flag to indicate that a direction change has been completed
}
```
#### Event handler for Button b
```c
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
```
### Display functions
```c

// Function used to display the snakes pixels through setting the X and Y values of each pixel to 15 
// Source - Function given in week 7 practial lab and allowed under brief requiemnt of only using materials covered within lecutures and labs
void display_snake()
{
    if (snake[0].x >=0 && snake[0].y >= 0) // Takes the postion of the snakes "head" and shows it on the grid and stays
        uBit.display.image.setPixelValue(snake[0].x, snake[0].y, 15);

    if (snake[length].x >= 0 && snake[length].y >= 0 )
        uBit.display.image.setPixelValue(snake[length].x, snake[length].y, 0); // Ereases the "tail" of the snake to finish simulating full movement
}
```
### Apple functions

### Scoring functions