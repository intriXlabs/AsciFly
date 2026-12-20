#include "../AsciFly.cpp"


int main(){
    ascifly af;
    af.hideCursor(); // hide cursor for better visual effect
    af.changeTotalFireflies(100); // set total fireflies to 100
    while(true){
        af.nextFrame();
        usleep(16667); // sleep for 50 milliseconds
    }
    return 0;
}