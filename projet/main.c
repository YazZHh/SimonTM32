#include "sys/clock.h"
#include <libopencm3/cm3/scb.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/stm32/exti.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/syscfg.h>
#include <libopencm3/stm32/usart.h>
#include <libopencm3/stm32/rng.h>
#include <libopencmsis/core_cm3.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define LED_1 GPIO7
#define LED_2 GPIO6
#define LED_3 GPIO4
#define LED_4 GPIO5

#define SWITCH_1 GPIO6
#define SWITCH_2 GPIO5
#define SWITCH_3 GPIO4
#define SWITCH_4 GPIO3

#define MAX_SEQENCE_LENGTH 50

uint32_t systick_cpt=0;
volatile uint32_t freq_systick=1000;
volatile uint8_t incr=1;

void init_LD1(void){
    rcc_periph_clock_enable(RCC_GPIOA);
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO7);
}

void init_LD2(void) {
    rcc_periph_clock_enable(RCC_GPIOA);
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO6);
}

void init_LD3(void){
    rcc_periph_clock_enable(RCC_GPIOA);
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO4);
}

void init_LD4(void){
    rcc_periph_clock_enable(RCC_GPIOA);
    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO5);
}

void init_led_group(void){
    init_LD1();
    init_LD2();
    init_LD3();
    init_LD4();
}

void set_led_group(void){
    gpio_set(GPIOA, LED_1);
    gpio_set(GPIOA, LED_2);
    gpio_set(GPIOA, LED_3);
    gpio_set(GPIOA, LED_4);
    
}

void clear_led_group(void){
    gpio_clear(GPIOA, LED_1);
    gpio_clear(GPIOA, LED_2);
    gpio_clear(GPIOA, LED_3);
    gpio_clear(GPIOA, LED_4);
}

void set_led(uint16_t led){
    gpio_set(GPIOA, led);
}

void clear_led(uint16_t led){
    gpio_clear(GPIOA, led);
}

uint16_t get_pin_from_index(int led_index){
    switch(led_index){
        case 1:
            return LED_1;
        case 2:
            return LED_2;
        case 3:
            return LED_3;
        case 4:
            return LED_4;
        default:
            return 0;
    }
}

void init_buttons_clocks(void){
    rcc_periph_clock_enable(RCC_GPIOB);
    rcc_periph_clock_enable(RCC_SYSCFG);
}

void init_SW1_GPIO(void){
    gpio_mode_setup(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, SWITCH_1);
}

void init_SW2_GPIO(void){
    gpio_mode_setup(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, SWITCH_2);
}

void init_SW3_GPIO(void){
    gpio_mode_setup(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, SWITCH_3);
}

void init_SW4_GPIO(void){
    gpio_mode_setup(GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, SWITCH_4);
}

void init_SW1_EXTI(void) {
    exti_select_source(EXTI3, GPIOB);
    exti_enable_request(EXTI3);
    exti_set_trigger(EXTI3, EXTI_TRIGGER_FALLING);
    exti_reset_request(EXTI3);
    nvic_enable_irq(NVIC_EXTI3_IRQ);
}

void init_SW2_EXTI(void) {
    exti_select_source(EXTI4, GPIOB);
    exti_enable_request(EXTI4);
    exti_set_trigger(EXTI4, EXTI_TRIGGER_FALLING);
    exti_reset_request(EXTI4);
    nvic_enable_irq(NVIC_EXTI4_IRQ);
}

void init_SW3_EXTI(void) {
    exti_select_source(EXTI5, GPIOB);
    exti_enable_request(EXTI5);
    exti_set_trigger(EXTI5, EXTI_TRIGGER_FALLING);
    exti_reset_request(EXTI5);
    nvic_enable_irq(NVIC_EXTI9_5_IRQ);
}

void init_SW4_EXTI(void) {
    exti_select_source(EXTI6, GPIOB);
    exti_enable_request(EXTI6);
    exti_set_trigger(EXTI6, EXTI_TRIGGER_FALLING);
    exti_reset_request(EXTI6);
    nvic_enable_irq(NVIC_EXTI9_5_IRQ);
}

void init_switches(void){
    init_buttons_clocks();
    init_SW1_GPIO();
    init_SW1_EXTI();
    init_SW2_GPIO();
    init_SW2_EXTI();
    init_SW3_GPIO();
    init_SW3_EXTI();
    init_SW4_GPIO();
    init_SW4_EXTI();
}

int is_on(uint16_t sw){
    return gpio_get(GPIOB, sw);
}

int generate_next_led_index(void) {
    return (rand() % 4) + 1;
}

void init_BP(void) {
    rcc_periph_clock_enable(RCC_GPIOC);
    gpio_mode_setup(GPIOC, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO13);
}

void button_irqPC13_init(void) {
    rcc_periph_clock_enable(RCC_SYSCFG);

    exti_select_source(EXTI13, GPIOC);

    exti_enable_request(EXTI13);
    exti_set_trigger(EXTI13, EXTI_TRIGGER_FALLING);
    exti_reset_request(EXTI13);

    nvic_enable_irq(NVIC_EXTI15_10_IRQ);
    nvic_set_priority(NVIC_EXTI15_10_IRQ, 200);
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

/* fonction agissant comme une barrière pour les accès mémoires */
inline static void barriere(void) { __asm__ volatile("" ::: "memory"); }

void init_USART(void) {
    rcc_periph_clock_enable(RCC_GPIOA);
    rcc_periph_clock_enable(RCC_USART2);
    gpio_mode_setup(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO2 | GPIO3);
    gpio_set_af(GPIOA, GPIO_AF7, GPIO2 | GPIO3);

    usart_set_baudrate(USART2, 9600);
    usart_set_databits(USART2, 8);
    usart_set_stopbits(USART2, USART_STOPBITS_1);
    usart_set_mode(USART2, USART_MODE_TX);
    usart_set_parity(USART2, USART_PARITY_NONE);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);

    usart_enable(USART2);
}

void systick_init(uint32_t freq) {
    systick_set_frequency(freq, get_SYSCLK());
    systick_counter_enable();
    systick_interrupt_enable();
}

/* La liste des traitants pré-configurés avec libopencm3 est disponible ici :
   http://libopencm3.org/docs/latest/stm32f4/html/group__CM3__nvic__isrprototypes__STM32F4.html
   en plus des traitants de bases visibles ici :
   http://libopencm3.org/docs/latest/stm32f4/html/group__CM3__nvic__defines.html

   Vous pourrez être particulièrement intéressés par
   - void sys_tick_handler(void)
   - void exti15_10_isr(void)
   - void usart2_isr(void)
*/

/* L'attibut "interrupt" n'est plus nécessaire sur l'architecture
 * ARM-Cortex-M4 : Les fonctions d'interruption respectent les
 * conventions d'appel de la plateforme.  Voir par exemple le
 * paragraphe "Exception Entry & Exit" de
 * https://interrupt.memfault.com/blog/arm-cortex-m-exceptions-and-nvic
 */
// __attribute__((interrupt))

volatile uint32_t led_on_time_ms = 0;
volatile uint16_t current_led_to_flash = 0;

void sys_tick_handler() {
    systick_cpt += incr; 
    
    // Gère le temps d'allumage des LEDs pour le feedback
    if (current_led_to_flash != 0) {
        if (led_on_time_ms < 100) { // Allume la LED pendant 100 ms (ou autre valeur)
            led_on_time_ms++;
        } else {
            // Le temps est écoulé, on éteint la LED et on réinitialise.
            clear_led(current_led_to_flash);
            current_led_to_flash = 0;
            led_on_time_ms = 0;
        }
    }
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
    /* À compléter */
    return 0;
}

/* Fonction non bloquante envoyant une chaîne par l'UART */
int _async_puts(const char *s) {
    /* Cette fonction doit utiliser un traitant d'interruption
     * pour gérer l'envoi de la chaîne s (qui doit rester
     * valide pendant tout l'envoi). Elle doit donc être
     * non bloquante (pas d'attente active non plus) et
     * renvoyer 0.
     *
     * Si une chaîne est déjà en cours d'envoi, cette
     * fonction doit renvoyer 1 (et ignorer la nouvelle
     * chaîne).
     *
     * Si s est NULL, le code de retour permet de savoir
     * si une chaîne est encore en cours d'envoi ou si
     * une nouvelle chaîne peut être envoyée.
     */
    /* À compléter */
    (void)s; // to avoid unused paramater warning
    return 0;
}

static volatile uint32_t mode = 0;

void exti15_10_isr() {
    exti_reset_request(EXTI13);
    mode = mode ^ 1; /* switch the mode value 0 <-> 1 */
}

void afficher(char c){
    printf("%c", c);
}

void retour_ligne(void){
    afficher(0x0A);
    afficher(0x0D);
}

volatile bool is_exti_enabled = true;

void disable_sw_exti(void) {
    exti_disable_request(EXTI3); // Switch 4
    exti_disable_request(EXTI4); // Switch 3
    exti_disable_request(EXTI5); // Switch 2
    exti_disable_request(EXTI6); // Switch 1
    exti_reset_request(EXTI3);
    exti_reset_request(EXTI4);
    exti_reset_request(EXTI5);
    exti_reset_request(EXTI6);
    is_exti_enabled = false;
}

void enable_sw_exti(void) {
    exti_reset_request(EXTI3);
    exti_reset_request(EXTI4);
    exti_reset_request(EXTI5);
    exti_reset_request(EXTI6);
    exti_enable_request(EXTI3);
    exti_enable_request(EXTI4);
    exti_enable_request(EXTI5);
    exti_enable_request(EXTI6);
    is_exti_enabled = true;
}

int sequence_master[MAX_SEQENCE_LENGTH];
int current_level_length = 0; 
volatile bool is_user_turn = false;
int user_input_index = 0;
volatile int pending_input = 0;

void check_user_input(int pressed_led_index) {
    uint16_t pin = get_pin_from_index(pressed_led_index);
    set_led(pin);
    current_led_to_flash = pin;
    led_on_time_ms = 0;

    if (sequence_master[user_input_index] == pressed_led_index) {
        user_input_index++;
        if (user_input_index == current_level_length)
            is_user_turn = false;
    } else {
        is_user_turn = false;
    }
}


void exti3_isr(void) {
    exti_reset_request(EXTI3);
    if (is_user_turn && pending_input == 0)
        pending_input = 1;
}

void exti4_isr(void) { 
    exti_reset_request(EXTI4);
    if (is_user_turn && pending_input == 0)
        pending_input = 2;
}

void exti9_5_isr(void) { 
    if (exti_get_flag_status(EXTI5)){
        exti_reset_request(EXTI5);
        if (is_user_turn && pending_input == 0)
            pending_input = 3;
    }
    if (exti_get_flag_status(EXTI6)){
        exti_reset_request(EXTI6);
        if (is_user_turn && pending_input == 0)
            pending_input = 4;
    }
}

int main(void) {
    init_led_group();
    init_USART();
    systick_init(1000);
    init_BP();
    init_switches();

    printf("\e[2J\e[1;1H\r\n"); // Pour clear le terminal
    printf("\e[01;31m\tSimonTM32 v0.1\e[00m\r\n");

    while(1){
        clear_led_group();
        retour_ligne();

        uint16_t tmp = 0;
        printf("Appuyez sur le bouton USER pour commencer la partie.");
        while (GPIOC_IDR & (1 << 13))
            tmp++;
        srand(tmp);

        while (1){
            current_level_length++;
            printf("\r\n--- NIVEAU %d ---\r\n", current_level_length);
            
            if (current_level_length <= MAX_SEQENCE_LENGTH)
                sequence_master[current_level_length - 1] = generate_next_led_index(); 
            else {
                printf("Niveau max atteint, fin de la partie !");
                break; 
            }

            for (int i = 0; i < current_level_length; i++) {            
                uint16_t pin = get_pin_from_index(sequence_master[i]);
                set_led(pin);
                printf("LED_%d", sequence_master[i]);
                retour_ligne();
                tempo_500ms();
                clear_led(pin);
                tempo_500ms();
            }

            is_user_turn = true;
            user_input_index = 0;
            
            printf("Votre tour ! Répétez la séquence...\r\n");

            while (is_user_turn && user_input_index < current_level_length) {
                if (pending_input != 0) {
                    int last_pressed_index = pending_input; 
                    disable_sw_exti();
                    check_user_input(last_pressed_index);
                    pending_input = 0;
                    uint16_t current_switch_pin = 0;
                    switch (last_pressed_index) {
                        case 1: current_switch_pin = SWITCH_4; break;
                        case 2: current_switch_pin = SWITCH_3; break;
                        case 3: current_switch_pin = SWITCH_2; break;
                        case 4: current_switch_pin = SWITCH_1; break;
                    }
                    if (is_on(current_switch_pin))
                        printf("ison");
                    else
                        printf("isoff");
                    retour_ligne();
                    
                    tempo_500ms();
                    while (is_on(current_switch_pin)) {
                        ;
                    }

                    printf("isoff2");
                    retour_ligne();
                    pending_input = 0;
                    enable_sw_exti();
                }
            }
            if (user_input_index == current_level_length) {
                printf("Réussi ! Préparation du niveau suivant...\r\n");
                tempo_500ms();
                enable_sw_exti();
            } else {
                printf("\r\nGAME OVER ! Vous avez atteint le niveau %d\r\n", current_level_length - 1);
                for (int i = 0; i < 3; i++) {
                    set_led_group();
                    tempo_500ms();
                    clear_led_group();
                    tempo_500ms();
                }
                enable_sw_exti();
                break;
            }
        }
        tempo_500ms();
        tempo_500ms();
        tempo_500ms();
        tempo_500ms();
        current_level_length = 0;
    }
    return 0;
}