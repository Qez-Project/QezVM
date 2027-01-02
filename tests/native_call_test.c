#include "../include/qezvm.h" // Даёт тесту состояние VM и функции исполнения.
#include "../include/opcodes.h" // Даёт опкоды и зарезервированные native target ID.

#include <stdlib.h> // malloc и free ресурсов тестовой VM.
#include <string.h> // memcpy при передаче тестового байткода VM.

static void append_u32(uint8_t* code, size_t* position, uint32_t value) { // Записывает little-endian операнд.
    code[(*position)++] = (uint8_t)value; // Записывает младший байт.
    code[(*position)++] = (uint8_t)(value >> 8); // Записывает второй байт.
    code[(*position)++] = (uint8_t)(value >> 16); // Записывает третий байт.
    code[(*position)++] = (uint8_t)(value >> 24); // Записывает старший байт.
} // Завершает запись 32-битного операнда.

static void append_string(uint8_t* code, size_t* position, const char* text) { // Добавляет PUSH_STRING к тестовой программе.
    size_t length = strlen(text); // Вычисляет число байтов строки.
    code[(*position)++] = OP_PUSH_STRING; // Сначала записывает опкод строки.
    append_u32(code, position, (uint32_t)length); // Сохраняет длину в формате VM.
    memcpy(code + *position, text, length); // Добавляет сами байты без завершающего нуля.
    *position += length; // Перемещает позицию за встроенные данные.
} // Завершает формирование строкового операнда.

static void append_native_call(uint8_t* code, size_t* position, uint32_t target) { // Добавляет OP_CALL с одним аргументом.
    code[(*position)++] = OP_CALL; // Записывает существующий опкод вызова.
    append_u32(code, position, target); // Записывает reserved target вместо адреса Qora-функции.
    append_u32(code, position, 1); // Передаёт один строковый аргумент.
} // Завершает формирование нативного вызова.

int main(void) { // Исполняет минимальный байткод для обеих встроенных функций.
    uint8_t code[64]; // Вмещает две строки, два вызова и возврат из main.
    size_t code_size = 0; // Отслеживает заполненную часть тестового массива.
    append_string(code, &code_size, "native"); // Подготавливает строку для __native_print.
    append_native_call(code, &code_size, QEZVM_NATIVE_PRINT_TARGET); // Проверяет вывод без перевода строки.
    append_string(code, &code_size, " println"); // Подготавливает вторую часть ожидаемой строки.
    append_native_call(code, &code_size, QEZVM_NATIVE_PRINTLN_TARGET); // Проверяет вывод с переводом строки.
    code[code_size++] = OP_PUSH; // Подготавливает нулевой код возврата main.
    append_u32(code, &code_size, 0); // Записывает значение main.
    code[code_size++] = OP_RET; // Завершает корневую функцию.

    QezVM vm; // Создаёт изолированное состояние для теста.
    qezvm_init(&vm); // Инициализирует стек, кадры и счётчики.
    vm.code = malloc(code_size); // Выделяет VM собственную копию программы.
    if (!vm.code) return 1; // Завершает тест, если память недоступна.
    memcpy(vm.code, code, code_size); // Передаёт подготовленный байткод VM.
    vm.code_size = code_size; // Ограничивает декодирование фактическим размером массива.
    int result = qezvm_run(&vm, 0); // Запускает нативные вызовы без отладочного текста в stdout.
    qezvm_free(&vm); // Освобождает байткод и оставшиеся значения.
    return result == 0 ? 0 : 1; // Считает успешным только корректный возврат из main.
} // Завершает тест нативного OP_CALL.
