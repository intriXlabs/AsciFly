#include "../AsciFly.cpp"

int main(){
    ascifly af;
    af.hideCursor();
    af.changeTotalFireflies(100);
    while(true){
        af.nextFrame();
        usleep(1000000/24); // 24 FPS
        //sleep(); //set it for windows
    }
    return 0;
}