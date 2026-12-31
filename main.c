#include <avr/io.h>
#include <util/delay.h>
#include <avr/sleep.h>
#include <avr/interrupt.h>

//TODO: 1.1 Unsigned Underflow beheben CHECK
//TODO: 1.2 Erster Wurf = 0 bzw. 2 beheben CHECK
//TODO: Flashen und testen
//TODO: 1.3
//TODO: 1.4
//TODO: 1.5
//TODO: 1.6
//TODO: 2.1
//TODO: 2.2
//TODO: 2.3
//TODO: 3.1
//TODO: 3.2
//TODO: 3.3
//TODO: 3.4
//TODO: 4.  Auf avr-gcc@14 wechseln

//OUTCLR = Ein Bit wird gecleart (und + invertiert -> var &= ~val)
//OUTSET = Ein Bit wird gesettet (oder)
//OUTTGL = Ein Bit wird invertiert (exclusive oder)

#define BUTTON_BM PIN0_bm

uint8_t counter = 6;

uint8_t port_a = 0xFF;
uint8_t port_c = 0xFF;
void mapping(uint8_t reg){
    port_a = 0xFF;
    port_c = 0xFF;
     
    if(reg & PIN1_bm){
        port_a &= ~PIN5_bm;
    }
    if(reg & PIN2_bm){
        port_c &= ~PIN2_bm;
    }
    if(reg & PIN3_bm){
        port_a &= ~PIN6_bm;
    }
    if(reg & PIN4_bm){
        port_a &= ~PIN4_bm;
    }
    if(reg & PIN5_bm){
        port_c &= ~PIN0_bm;
    }
    if(reg & PIN6_bm){
        port_a &= ~PIN7_bm;
    }
    if(reg & PIN7_bm){
        port_c &= ~PIN1_bm;
    }
}

void clear(){
    PORTC.OUT = 0xFF;
    PORTA.OUT = 0xFF;
}

void render_dice(uint8_t number){
    switch(number){
        case 0:
            mapping(0b00000000);
            break;
        case 1:
            mapping(0b00010000);
            break;
        case 2:
            mapping(0b10000010);
            break;
        case 3:
            mapping(0b10010010);
            break;
        case 4:
            mapping(0b11000110);
            break;
        case 5:
            mapping(0b11010110);
            break;
        case 6:
            mapping(0b11101110);
            break;
        default:
            //mapping(0b00000000);
            break;
    }
    PORTA_OUT = port_a;
    PORTC_OUT = port_c;
}

uint8_t dice(){
    return counter % 6 + 1;
}

/*
uint8_t debounce(){
    debouncebuffer = debouncebuffer << 1 | (~(PORTB.IN & (1 << 0))); 
    if(debouncebuffer){
        return 1;
    }
    else {
        return 0;
    }
}*/

void animation_1(){
    uint8_t time = UINT8_MAX;
    
    for(uint8_t i = 0; i < 25; i++){
        render_dice(i % 6 + 1);
        for(uint8_t j = 0; j < time; j++){
            _delay_ms(1);
        }
        time -= 10;
    }
}

int main(){ 
    PORTB.DIRCLR = BUTTON_BM; // Button als Eingang definieren
    PORTB.PIN0CTRL |= PORT_PULLUPEN_bm; // Button für die Rndm funktion definieren
    PORTB.PIN0CTRL |= PORT_ISC_BOTHEDGES_gc; // Button für den Deepsleep definieren
    
    sei(); // globalen interrupt setzen ('set enable interrupt')
    
    // Register A und B auf Ausgänge setzen
    PORTA.DIRSET = 0b11111110;
    PORTC.DIRSET = 0xFF;
    
    uint8_t result = 1;
    clear();
    
    SLPCTRL.CTRLA = SLEEP_MODE_PWR_DOWN;
    SLPCTRL.CTRLA |= SLPCTRL_SEN_bm;
    sleep_cpu();
    SLPCTRL.CTRLA &= ~SLPCTRL_SEN_bm;
    
    while(1){
        if((PORTB.IN & BUTTON_BM)){
            result = dice();
        }
        else {
            animation_1();
            render_dice(result);
        }
        
        if(counter >= UINT8_MAX){
        counter = 6;
        }
        counter++;
    }
}

ISR(PORTB_PORT_vect){
    PORTB.INTFLAGS |= PIN0_bm;
    render_dice(0);
}
