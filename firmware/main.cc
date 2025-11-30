#include <generated/csr.h>
#include <uart.h>
#include <irq.h>

// Configurações
static constexpr uint32_t DELAY_CYCLES = 80000;
static constexpr uint8_t NUM_LEDS = 8;

// Função de delay simples
static void delay(uint32_t cycles) {
    for (volatile uint32_t i = 0; i < cycles; ++i);
}

// Controle dos LEDs (com fallback seguro)
static void write_leds(uint8_t value) {
#ifdef CSR_LEDS_OUT_ADDR
    leds_out_write(value);
#endif
}

// Teste de LEDs com padrão de "respiração"
static void led_breathe_test() {
    // Fade in
    for (uint8_t i = 0; i < NUM_LEDS; ++i) {
        write_leds(1u << i);
        delay(DELAY_CYCLES);
    }
    
    // Fade out
    for (uint8_t i = NUM_LEDS - 1; i > 0; --i) {
        write_leds(1u << i);
        delay(DELAY_CYCLES);
    }
    
    write_leds(0);
}

// Handler de interrupção vazio mas necessário
extern "C" void isr(void) {}

int main() {
    // Inicialização básica do sistema
    uart_init();
    
    // Teste inicial dos LEDs
    led_breathe_test();
    
    // Loop principal
    while (true) {
        // Aqui pode ser adicionada lógica futura
        delay(DELAY_CYCLES * 10);
    }

    return 0;
}