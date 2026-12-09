#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <stdbool.h>


const uint LED_PIN = 14;
const uint BUTTON_PIN = 15;

const uint DEBOUNCE_MS = 20;

int main(){
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT); // так как сюда подрубаем светодиод, это выход
    gpio_put(LED_PIN, 0); // ставим что на ножке кот подрублена к светодиоду напряжение 0 Вольт и светодиод гореть не будет

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);


    bool led = false;
    bool previous = false;

    bool current = true;
    while(1){
        current = gpio_get(BUTTON_PIN);

        if(previous == true && current == false ) // false- кнопка нажата
        {
            led = !led; //меняет напряжение на пине светодиода на 3.3 В
            gpio_put(LED_PIN, led); //при нажатии кладем 3.3 в на светодиод
        }

        previous = current;
    }

}