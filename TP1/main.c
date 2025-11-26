#include "sys/clock.h"
#include <libopencm3/cm3/scb.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/usart.h>
#include <libopencmsis/core_cm3.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

void init_LD2(void) {
    /* on positionne ce qu'il faut dans les différents
       registres concernés */
    RCC_AHB1ENR |= 0x01;
    GPIOA_MODER = (GPIOA_MODER & 0xFFFFF3FF) | 0x00000400;
    GPIOA_OTYPER &= ~(0x1 << 5);
    GPIOA_OSPEEDR |= 0x03 << 10;
    GPIOA_PUPDR &= 0xFFFFF3FF;
}

void init_PB(void) {
    RCC_AHB1ENR |= 4;
    GPIOC_MODER = (GPIOC_MODER & ~GPIO_MODE_MASK(13)) | GPIO_MODE(13, GPIO_MODE_INPUT);
    GPIOC_PUPDR &= 0xFFFFFFFF1;
}

/* Ne pas optimiser cette fonction : on dépend du nombre
 * approximatif d'instructions qu'elle exécute
 */
__attribute__((optimize("O0"))) void tempo_500ms(void) {
    volatile uint32_t duree;
    /* estimation, suppose que le compilateur n'optimise pas trop... */
    for (duree = 0; duree < 5600000; duree++) {
        ;
    }
}

void init_USART(void) {
    GPIOA_MODER = (GPIOA_MODER & 0xFFFFFF0F) | 0x000000A0;
    GPIOA_AFRL = (GPIOA_AFRL & 0xFFFF00FF) | 0x00007700;
    USART2_BRR = get_APB1CLK() / 9600;
    USART2_CR3 = 0;
    USART2_CR2 = 0;
}

void _putc(const char c) {
    while ((USART2_SR & 0x80) == 0)
        ;
    USART2_DR = c;
}

void _puts(const char *c) {
    int len = strlen(c);
    for (int i = 0; i < len; i++) {
        _putc(c[i]);
    }
}

char _getc(void) {
    char c;
    scanf("%c", &c);
    return c;
}

void button(void){
    if (GPIOC_IDR & (1 << 13)){     // Bouton relâché
        GPIOA_BSRR = GPIO5 << 16;
    } else {                        // Bouton appuyéé
        GPIOA_BSRR = GPIO5;
    }
}

void clignote(void){
    GPIOA_BSRR = GPIO5;             // Éteindre la led
    tempo_500ms();
    tempo_500ms();
    GPIOA_BSRR = GPIO5 << 16;       // Allumer la led
    tempo_500ms();
    tempo_500ms();
}

void programme_3(void){
    if (GPIOC_IDR & (1 << 13)){     // Bouton relaché
        clignote();
    } else {                        // Bouton appuyé
        GPIOA_BSRR = GPIO5;
    }
}

void afficher(char c){
    printf("%c", c);
}

void retour_ligne(void){

    afficher(0x0A);
    afficher(0x0D);
}

int main(void) {
    printf("\e[2J\e[1;1H\r\n");
    printf("\e[01;32m*** Welcome to Nucleo F446 ! ***\e[00m\r\n");

    printf("\e[01;31m\t%08lx-%08lx-%08lx\e[00m\r\n", DESIG_UNIQUE_ID0,
           DESIG_UNIQUE_ID1, DESIG_UNIQUE_ID2);
    printf("SYSCLK = %9lu Hz\r\n", get_SYSCLK());
    printf("AHBCLK = %9lu Hz\r\n", get_AHBCLK());
    printf("APB1CLK= %9lu Hz\r\n", get_APB1CLK());
    printf("APB2CLK= %9lu Hz\r\n", get_APB2CLK());
    printf("\r\n");

    
    init_LD2();
    init_USART();
    init_PB();

    // while (1){
    //     if (GPIOC_IDR & (1 << 13)){     // Bouton relaché
    //         afficher('P');
    //         afficher('o');
    //         afficher('l');
    //         afficher('y');
    //         afficher('t');
    //         afficher('e');
    //         afficher('c');
    //         afficher('h');
    //     } else {                        // Bouton appuyé
    //         retour_ligne();
    //         afficher('G');
    //         afficher('r');
    //         afficher('e');
    //         afficher('n');
    //         afficher('o');
    //         afficher('b');
    //         afficher('l');
    //         afficher('e');
    //     }
    // }
    afficher('P');
    afficher('o');
    afficher('l');
    afficher('y');
    afficher('t');
    afficher('e');
    afficher('c');
    afficher('h');
    tempo_500ms();
    tempo_500ms();
    retour_ligne();
    afficher('G');
    afficher('r');
    afficher('e');
    afficher('n');
    afficher('o');
    afficher('b');
    afficher('l');
    afficher('e');
    return 0;
}
