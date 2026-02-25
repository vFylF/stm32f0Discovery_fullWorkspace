// Простой startup файл на C вместо ассемблера

// Объявляем main как функцию без возврата
void main(void);

// Таблица векторов прерываний
__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) = {
    (void(*)(void))0x20002000,  // Начальный стек (конец RAM)
    (void(*)(void))main,        // Reset_Handler - явное приведение типа
    
    // Остальные векторы - заглушки
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  // Reserved
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  // More reserved
};

// Функция сброса - просто вызываем main
__attribute__((naked)) void Reset_Handler(void) {
    __asm volatile(
        "ldr r0, =_estack\n"    // Устанавливаем стек
        "mov sp, r0\n"
        "bl main\n"              // Переходим в main
        "b .\n"                  // Бесконечный цикл если main вернется
    );
}

// Заглушки для остальных прерываний
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

void Default_Handler(void) {
    while(1);
}

// Определяем end для newlib (нужно для _sbrk)
char *end __attribute__((section(".bss"))) = 0;