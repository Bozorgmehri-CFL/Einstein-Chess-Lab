
#ifndef EINSTEINPIECE_H
#define EINSTEINPIECE_H

class Piece
{
public:
    enum class Color
    {
        Red,
        Blue,
        None
    };

    explicit Piece(Color color, int row, int col);

    
    Color getColor() const;
    int getRow() const;
    int getCol() const;
    int getNumber() const;
    
    void setRow(int r);
    void setCol(int c);

    bool assignNumber(int number);
    bool isNumberAssigned() const;

    void kill();
    bool isKilled() const;
    void revive();

private: 
    Color color;
    
    int row;
    int col;

    int number = -1;
    
    bool isAlive = true;
};

#endif