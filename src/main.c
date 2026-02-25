// Полностью самодостаточный код без зависимостей от newlib
#define RCC_AHBENR  (*(volatile unsigned int *)(0x40021014))
#define GPIOA_IDR   (*(volatile unsigned int *)(0x48000010))
#define GPIOC_MODER (*(volatile unsigned int *)(0x48000800))
#define GPIOC_BSRR  (*(volatile unsigned int *)(0x48000818))
#define GPIOC_BRR   (*(volatile unsigned int *)(0x48000828))

// Простая задержка
void delay(volatile unsigned int count) {
    while(count--);
}

// Чтение кнопки с антидребезгом
int button_pressed(void) {
    static int last_state = 0;
    static int debounce = 0;
    
    int state = (GPIOA_IDR & (1 << 0)) ? 1 : 0;
    
    if(state != last_state) {
        debounce = 5000;
        last_state = state;
    }
    
    if(debounce > 0) {
        debounce--;
        if(debounce == 0 && state == 1) {
            return 1;
        }
    }
    return 0;
}

// Состояния светодиодов
int led_green = 0;  // PC9
int led_blue = 0;   // PC8

// Обновление светодиодов
void update_leds(void) {
    if(led_green) GPIOC_BSRR = (1 << 9);
    else GPIOC_BRR = (1 << 9);
    
    if(led_blue) GPIOC_BSRR = (1 << 8);
    else GPIOC_BRR = (1 << 8);
}

// Главная функция
int main(void) {
    // Включаем тактирование
    RCC_AHBENR |= (1 << 17) | (1 << 19);  // GPIOA + GPIOC
    
    // Настраиваем пины
    GPIOC_MODER |= (1 << 16) | (1 << 18);  // PC8, PC9 как выходы
    
    // Гасим светодиоды
    GPIOC_BRR = (1 << 8) | (1 << 9);
    
    // Приветственная вспышка
    GPIOC_BSRR = (1 << 8) | (1 << 9);
    delay(500000);
    GPIOC_BRR = (1 << 8) | (1 << 9);
    
    int press_count = 0;
    int wait_counter = 0;
    
    while(1) {
        // Проверяем кнопку
        if(button_pressed()) {
            press_count++;
            wait_counter = 0;
        }
        
        // Ждем завершения серии нажатий
        if(press_count > 0) {
            wait_counter++;
            
            // Если прошло достаточно времени без нажатий
            if(wait_counter > 50000) {
                // Обрабатываем серию нажатий
                if(press_count == 1) {
                    led_green = !led_green;  // Переключить зеленый
                }
                else if(press_count == 2) {
                    led_blue = !led_blue;    // Переключить синий
                }
                else if(press_count == 3) {
                    led_green = !led_green;  // Переключить оба
                    led_blue = !led_blue;
                }
                else {
                    led_green = 0;            // Выключить все
                    led_blue = 0;
                }
                
                update_leds();
                press_count = 0;
                
                // Подтверждение миганием
                delay(200000);
            }
        }
        
        delay(100);
    }
}

// ВАЖНО: Добавляем все системные вызовы, которые могут понадобиться
void _exit(int status) { while(1); }
int _close(int file) { return -1; }
int _lseek(int file, int ptr, int dir) { return 0; }
int _read(int file, char *ptr, int len) { return 0; }
int _write(int file, char *ptr, int len) { return len; }
int _fstat(int file, void *st) { return 0; }
int _isatty(int file) { return 1; }

// Вместо _sbrk, который требует end, используем свою реализацию
void * _sbrk(int incr) {
    static char *heap_end = 0;
    char *prev_heap_end;
    
    if (heap_end == 0) {
        heap_end = (char *)0x20002000;  // Адрес начала кучи
    }
    prev_heap_end = heap_end;
    heap_end += incr;
    return prev_heap_end;
    return 0;
}

// Обработчики прерываний
void NMI_Handler(void) { while(1); }
void HardFault_Handler(void) { while(1); }
void SVC_Handler(void) { while(1); }
void PendSV_Handler(void) { while(1); }
void SysTick_Handler(void) { while(1); }
void WWDG_IRQHandler(void) { while(1); }