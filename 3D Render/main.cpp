#include "pch.h"
#include "SFML/Graphics.hpp"
#include <vector>
#include <iostream>
#include <random>

using namespace winrt;
using namespace Windows::Foundation;

std::vector<sf::RectangleShape> listSquare;
std::vector<std::string> squaresStates;
std::vector<bool> lengthSquare;

int vectorialPositionToListPosition(sf::Vector2i vectorialPosition)
{

    int listPosition;

    listPosition = vectorialPosition.y * 100 + vectorialPosition.x;

    return listPosition;

}

sf::Vector2i listPositionToVectorialPosition(int listPosition)
{

    sf::Vector2i vectorialPosition;

    vectorialPosition = sf::Vector2i((static_cast<float>(listPosition) / 100 - static_cast<int>(listPosition/100)) * 100, static_cast<int>(listPosition / 100));

    return vectorialPosition;

}

int CheckAround(sf::Vector2i squarePosition)
{
    std::vector<sf::Vector2i> checkAroundVectors;
    checkAroundVectors.push_back(sf::Vector2i(-1, 0));
    checkAroundVectors.push_back(sf::Vector2i(0, -1));
    checkAroundVectors.push_back(sf::Vector2i(1, 0));
    checkAroundVectors.push_back(sf::Vector2i(0, 1));

    sf::Vector2i temporaryVector2;

    int smallestNumber = 99999;


    for (int i = 0; i < checkAroundVectors.size(); i++)
    {

        temporaryVector2 = squarePosition + checkAroundVectors[i];
        if(temporaryVector2.x >= 0 && temporaryVector2.x <= 99 && temporaryVector2.y >= 0 && temporaryVector2.y <= 99)
        {

            if (squaresStates[vectorialPositionToListPosition(temporaryVector2)] != "none" && squaresStates[vectorialPositionToListPosition(temporaryVector2)] != "hunter" && squaresStates[vectorialPositionToListPosition(temporaryVector2)] != "wall")
            {

                if (squaresStates[vectorialPositionToListPosition(temporaryVector2)] == "target")
                {

                    smallestNumber = 0;
                    break;

                }
                else 
                {

                    if(std::stoi((squaresStates[vectorialPositionToListPosition(temporaryVector2)])) < smallestNumber)
                    {
                        
                        smallestNumber = std::stoi((squaresStates[vectorialPositionToListPosition(temporaryVector2)]));
                    
                    }

                }

            }
        
        }

    }

    smallestNumber++;
    return smallestNumber;

}

sf::Vector2i CheckAroundGetPosition(sf::Vector2i squarePosition)
{
    std::vector<sf::Vector2i> checkAroundVectors;
    checkAroundVectors.push_back(sf::Vector2i(-1, 0));
    checkAroundVectors.push_back(sf::Vector2i(0, -1));
    checkAroundVectors.push_back(sf::Vector2i(1, 0));
    checkAroundVectors.push_back(sf::Vector2i(0, 1));

    sf::Vector2i temporaryVector2;

    int smallestNumber = 99999;
    sf::Vector2i bestWay;


    for (int i = 0; i < checkAroundVectors.size(); i++)
    {

        temporaryVector2 = squarePosition + checkAroundVectors[i];
        if (temporaryVector2.x >= 0 && temporaryVector2.x <= 99 && temporaryVector2.y >= 0 && temporaryVector2.y <= 99)
        {

            if (squaresStates[vectorialPositionToListPosition(temporaryVector2)] != "none" && squaresStates[vectorialPositionToListPosition(temporaryVector2)] != "hunter" && squaresStates[vectorialPositionToListPosition(temporaryVector2)] != "wall")
            {

                if (squaresStates[vectorialPositionToListPosition(temporaryVector2)] == "target")
                {

                    smallestNumber = 0;
                    bestWay = temporaryVector2;
                    break;

                }
                else
                {

                    if (std::stoi((squaresStates[vectorialPositionToListPosition(temporaryVector2)])) < smallestNumber)
                    {

                        smallestNumber = std::stoi((squaresStates[vectorialPositionToListPosition(temporaryVector2)]));
                        bestWay = temporaryVector2;

                    }

                }

            }

        }

    }

    return bestWay;

}


int main()
{

    int positionX = 1;
    int positionY = 1;
    int space = 8;

    sf::Vector2i choosenSquare;

    sf::RenderWindow window(sf::VideoMode(800, 800), "Path Finding Algorithm");

    std::random_device random;
    std::mt19937 gen(random());
    std::uniform_int_distribution<> dis(0, 99);

    sf::Vector2i hunterSquarePosition;
    sf::Vector2i targetSquarePosition;

    int noneCounter;


    while ( positionY <= 800 ) 
    {

        sf::RectangleShape square(sf::Vector2f(8, 8));
        square.setFillColor(sf::Color::White);
        square.setPosition(positionX, positionY);


        listSquare.push_back(square);
        squaresStates.push_back("none");
        lengthSquare.push_back(false);

        positionX += space;
        if(positionX >= 800)
        {
        
            positionY += space;
            positionX = 1;

        }

    }



    choosenSquare = sf::Vector2i(dis(gen), dis(gen));
    hunterSquarePosition = choosenSquare;

    squaresStates[vectorialPositionToListPosition(choosenSquare)] = "hunter";
    listSquare[vectorialPositionToListPosition(choosenSquare)].setFillColor(sf::Color::Red);

    choosenSquare = sf::Vector2i(dis(gen), dis(gen));
    targetSquarePosition = choosenSquare;

    squaresStates[vectorialPositionToListPosition(choosenSquare)] = "target";
    listSquare[vectorialPositionToListPosition(choosenSquare)].setFillColor(sf::Color::Blue);
    lengthSquare[vectorialPositionToListPosition(choosenSquare)] = true;



    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
            
                window.close();

            }


            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space)
            {

                for (int ii = 0; ii < 1; ii++)
                {

                    noneCounter = 1;
                    std::string stringCheckAround;
                    int intCheckAround;
                    bool boolOnTheRight;
                    sf::Vector2i cursor;
                    sf::Vector2i direction = sf::Vector2i(0, -1);

                    cursor = targetSquarePosition + sf::Vector2i(-1, 0);
                    while (noneCounter != 0)
                    {

                        if (cursor.x >= 0 && cursor.x <= 99 && cursor.y >= 0 && cursor.y <= 99)
                        {
                            if (lengthSquare[vectorialPositionToListPosition(cursor)] == false)
                            {

                                stringCheckAround = squaresStates[vectorialPositionToListPosition(cursor + sf::Vector2i(-direction.y, direction.x))];
                                boolOnTheRight = lengthSquare[vectorialPositionToListPosition(cursor + sf::Vector2i(-direction.y, direction.x))];

                                if (boolOnTheRight == true)
                                {


                                    if (squaresStates[vectorialPositionToListPosition(cursor)] == "none")
                                    {


                                        squaresStates[vectorialPositionToListPosition(cursor)] = std::to_string(CheckAround(cursor));

                                    }



                                    lengthSquare[vectorialPositionToListPosition(cursor)] = true;

                                }
                                else
                                {


                                    if (squaresStates[vectorialPositionToListPosition(cursor)] == "none")
                                    {

                                        squaresStates[vectorialPositionToListPosition(cursor)] = std::to_string(CheckAround(cursor));

                                    }


                                    direction = sf::Vector2i(-direction.y, direction.x);

                                    lengthSquare[vectorialPositionToListPosition(cursor)] = true;




                                }

                            }

                        }
                        

                        cursor += direction;

                        if (cursor.x < 0 || cursor.x > 99 || cursor.y < 0 || cursor.y > 99)
                        {

                            cursor -= direction;
                            direction = sf::Vector2i(-direction.y, direction.x);

                        }

                        noneCounter = 0;
                        for (int i = 0; i < squaresStates.size(); i++)
                        {

                            if (squaresStates[i] == "none")
                            {

                                noneCounter++;

                            }

                        }

                    }

                    cursor = hunterSquarePosition;

                    while (cursor != targetSquarePosition)
                    {

                        cursor = CheckAroundGetPosition(cursor);

                        if (squaresStates[vectorialPositionToListPosition(cursor)] != "target")
                        {

                            listSquare[vectorialPositionToListPosition(cursor)].setFillColor(sf::Color::Yellow);

                        }


                        window.clear();

                        for (int i = 0; i < listSquare.size(); i++)
                        {

                            window.draw(listSquare[i]);

                        }

                        window.display();

                    }

                }

            }


        }

        window.clear();
        
        for (int i = 0; i < listSquare.size(); i++)
        {

            window.draw(listSquare[i]);

        }

        window.display();

        if(sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {

            if (sf::Vector2i(static_cast<int>(sf::Mouse::getPosition(window).x / 8), static_cast<int>(sf::Mouse::getPosition(window).y / 8)) != hunterSquarePosition && sf::Vector2i(static_cast<int>(sf::Mouse::getPosition(window).x / 8), static_cast<int>(sf::Mouse::getPosition(window).y / 8)) != targetSquarePosition)
            {

                squaresStates[vectorialPositionToListPosition(sf::Vector2i(static_cast<int>(sf::Mouse::getPosition(window).x / 8), static_cast<int>(sf::Mouse::getPosition(window).y / 8)))] = "wall";
                listSquare[vectorialPositionToListPosition(sf::Vector2i(static_cast<int>(sf::Mouse::getPosition(window).x / 8), static_cast<int>(sf::Mouse::getPosition(window).y / 8)))].setFillColor(sf::Color::Black);

            }

        }

    }

    return 0;
}
