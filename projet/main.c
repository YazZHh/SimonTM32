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
#include <libopencm3/stm32/timer.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define LED_1 GPIO7
#define LED_2 GPIO6
#define LED_3 GPIO4
#define LED_4 GPIO5

#define SWITCH_1 GPIO3
#define SWITCH_2 GPIO4
#define SWITCH_3 GPIO5
#define SWITCH_4 GPIO6

#define MAX_SEQENCE_LENGTH 50

#define NOTE_C4  262
#define NOTE_E4  330
#define NOTE_G4  392
#define NOTE_C5  523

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

void init_BUZZER_GPIO(void){
    rcc_periph_clock_enable(RCC_GPIOB);
    gpio_mode_setup(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO9);
    gpio_set_af(GPIOB, GPIO_AF2, GPIO9);
}

void init_BUZZER_PWM(void) {
    rcc_periph_clock_enable(RCC_TIM4);
    timer_set_prescaler(TIM4, 84 - 1);
    timer_set_mode(TIM4, TIM_CR1_CKD_CK_INT, TIM_CR1_CMS_EDGE, TIM_CR1_DIR_UP);
    timer_enable_preload(TIM4);
    timer_continuous_mode(TIM4);
    timer_set_oc_mode(TIM4, TIM_OC4, TIM_OCM_PWM1);
    timer_enable_oc_preload(TIM4, TIM_OC4);
    timer_set_oc_polarity_high(TIM4, TIM_OC4);
    timer_enable_oc_output(TIM4, TIM_OC4);
    timer_enable_counter(TIM4);
}

void init_BUZZER(void){
    init_BUZZER_GPIO();
    init_BUZZER_PWM();
}

void buzzer_play(uint32_t freq) {
    if (freq == 0) {
        timer_disable_oc_output(TIM4, TIM_OC4);
        return;
    }
    uint32_t period = 1000000 / freq;
    timer_set_period(TIM4, period);
    timer_set_oc_value(TIM4, TIM_OC4, 50);
    timer_enable_oc_output(TIM4, TIM_OC4);
}

void buzzer_stop(void) {
    timer_disable_oc_output(TIM4, TIM_OC4);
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

__attribute__((optimize("O0"))) void tempo_500ms(void) {
    volatile uint32_t duree;
    for (duree = 0; duree < 5600000; duree++) {
        ;
    }
}

void tempo_set_ms(uint32_t ms) {
    uint32_t start = systick_cpt;
    while ((systick_cpt - start) < ms) {
        __asm__("nop");
    }
}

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

volatile uint32_t led_on_time_ms = 0;
volatile uint16_t current_led_to_flash = 0;
volatile uint16_t freq_buzzer = 0;

void sys_tick_handler() {
    systick_cpt += incr; 
    if (current_led_to_flash != 0) {
        if (led_on_time_ms < 500) {
            buzzer_play(freq_buzzer);
            led_on_time_ms++;
        } else {
            buzzer_stop();
            clear_led(current_led_to_flash);
            current_led_to_flash = 0;
            led_on_time_ms = 0;
        }
    }
}

static volatile uint32_t mode = 0;

void exti15_10_isr() {
    exti_reset_request(EXTI13);
    mode = mode ^ 1;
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
    exti_disable_request(EXTI3);
    exti_disable_request(EXTI4);
    exti_disable_request(EXTI5);
    exti_disable_request(EXTI6);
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

// Les 3 fonctions suivantes gèrent les interruptions causées par les interrupteurs.
void exti3_isr(void) {
    exti_reset_request(EXTI3);
    if (is_user_turn && pending_input == 0)
        pending_input = 4;
}

void exti4_isr(void) { 
    exti_reset_request(EXTI4);
    if (is_user_turn && pending_input == 0)
        pending_input = 3;
}

void exti9_5_isr(void) { 
    if (exti_get_flag_status(EXTI5)){
        exti_reset_request(EXTI5);
        if (is_user_turn && pending_input == 0)
            pending_input = 2;
    }
    if (exti_get_flag_status(EXTI6)){
        exti_reset_request(EXTI6);
        if (is_user_turn && pending_input == 0)
            pending_input = 1;
    }
}

int main(void) {
    init_led_group();
    init_USART();
    systick_init(1000);
    init_BP();
    init_switches();
    init_BUZZER();

    printf("\e[2J\e[1;1H\r\n"); // Pour clear le terminal
    // printf("\e[1;4;31mSimonTM32 v1.0\e[00m");
    printf("\e[1;31m   _____ _                    _______ __  __ ____ ___  ");
    retour_ligne();
    printf("  / ____(_)      v1.0        |__   __|  \\/  |___ \\__ \\ ");
    retour_ligne();
    printf(" | (___  _ _ __ ___   ___  _ __ | |  | \\  / | __) | ) |");
    retour_ligne();
    printf("  \\___ \\| | '_ ` _ \\ / _ \\| '_ \\| |  | |\\/| ||__ < / / ");
    retour_ligne();
    printf("  ____) | | | | | | | (_) | | | | |  | |  | |___) / /_ ");
    retour_ligne();
    printf(" |_____/|_|_| |_| |_|\\___/|_| |_|_|  |_|  |_|____/____|\e[0m");

    retour_ligne();

    while(1){
        clear_led_group();
        retour_ligne();

        // On trouve une graine pour avoir une partie aléatoire
        uint16_t tmp = 0;
        printf("\e[90mAppuyez sur le bouton USER pour commencer la partie.\e[0m");
        retour_ligne();
        retour_ligne();
        while (GPIOC_IDR & (1 << 13))
            tmp++;
        srand(tmp);

        buzzer_play(2000);
        tempo_set_ms(200);
        buzzer_stop();

        current_level_length = 0;
        while (1){
            current_level_length++;
            printf("\e[4;33mNIVEAU %d\e[0m", current_level_length);
            retour_ligne();
            
            if (current_level_length <= MAX_SEQENCE_LENGTH)
                sequence_master[current_level_length - 1] = generate_next_led_index(); 
            else {
                printf("Niveau max atteint, fin de la partie !");
                break; 
            }

            // Affichage de la séquence de led courante que l'utilisateur aura à répéter
            for (int i = 0; i < current_level_length; i++) {            
                uint16_t pin = get_pin_from_index(sequence_master[i]);
                set_led(pin);
                tempo_500ms();
                clear_led(pin);
                tempo_500ms();
            }

            is_user_turn = true;
            user_input_index = 0;
            
            freq_buzzer = 300;
            printf("Votre tour ! Répétez la séquence...\r\n");

            // Gestion de l'entrée utilisateur
            while (is_user_turn && user_input_index < current_level_length) {
                if (pending_input != 0) {
                    int last_pressed_index = pending_input; 
                    disable_sw_exti();
                    check_user_input(last_pressed_index);
                    pending_input = 0;
                    freq_buzzer += 20;

                    uint16_t current_switch_pin = 0;
                    switch (last_pressed_index) {
                        case 1: current_switch_pin = SWITCH_4; break;
                        case 2: current_switch_pin = SWITCH_3; break;
                        case 3: current_switch_pin = SWITCH_2; break;
                        case 4: current_switch_pin = SWITCH_1; break;
                    }

                    tempo_500ms();
                    while (is_on(current_switch_pin)){;}
                    tempo_500ms();
                    enable_sw_exti();
                }
            }
            if (user_input_index == current_level_length) {
                printf("\e[32mRéussi ! \e[0mPréparation du niveau suivant...");
                tempo_500ms();
                enable_sw_exti();
            } else {
                retour_ligne();
                printf("\e[1;31mGAME OVER ! \e[0mVous avez atteint le niveau %d", current_level_length - 1);
                retour_ligne();
                for (int i = 0; i < 3; i++) {
                    set_led_group();
                    buzzer_play(100);
                    tempo_500ms();
                    clear_led_group();
                    buzzer_stop();
                    tempo_500ms();
                }
                enable_sw_exti();
                break;
            }
            retour_ligne();
            retour_ligne();
        }
        tempo_500ms();
        tempo_500ms();
    }
    return 0;
}