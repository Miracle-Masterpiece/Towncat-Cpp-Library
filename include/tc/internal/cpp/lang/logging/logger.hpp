#ifndef JSTD_CPP_LANG_LOGGING_LOGGER_H
#define JSTD_CPP_LANG_LOGGING_LOGGER_H

#undef ERROR

#include <tc/internal/cpp/lang/string.hpp>

namespace tc
{
class throwable;
class ostream;
namespace log
{

namespace level
{
    enum elevel
    {
        info,   /* информация       */
        warning,   /* предупреждение   */
        errror,  /* ошибка           */
        except  /* исключение       */
    };
}

/**
 * Класс логгера для логирования.
 */
class logger {
    
    /**
     * выходной поток в который сохраняются логи
     */
    ostream* m_out;
    
    /**
     * 
     */
    tc::string m_buffer;
    
public:
    /**
     * Создаёт логгер, сообщения которого будут логироваться в консоль.
     */
    logger(tca::allocator* alloc = tca::get_default_allocator());
    
    /**
     * Создаёт логгер, сообщения которого будут записаны в выходной поток.
     * 
     * @param out
     *      Поток вывода, в который будут записываться сообщения.
     */
    logger(ostream* out, tca::allocator* alloc = tca::get_default_allocator());
    
    /**
     * Конструктор перемещения.
     * 
     * @param other
     *      Объект из которого будут перемещены данные.
     */
    logger(logger&& other);
    
    /**
     * Оператор перемещения.
     * 
     * @param other
     *      Объект из которого будут перемещены данные.
     * 
     * @return
     *      Этот объект.
     */
    logger& operator= (logger&& other);
    
    /**
     * 
     */
    ~logger();
    
    /**
     * Записывает строку с отметкой предупрежления.
     * 
     * @param msg
     *      Строка, которая будет записана в лог в качестве предупреждения.
     *      Строка должна оканчиваться на нуль-терминатор!
     * 
     * @throws null_pointer_exception (In debug build)
     *      Если msg равно nullptr;
     */
    void warn(const char* msg);
    
    /**
     * Записывает строку с отметкой информации.
     * 
     * @param msg
     *      Строка, которая будет записана в лог в качестве информации.
     *      Строка должна оканчиваться на нуль-терминатор!
     * 
     * @throws null_pointer_exception
     *      Если msg равно nullptr;
     */
    void info(const char* msg);
    
    /**
     * Записывает строку с отметкой ошибки.
     * 
     * @param msg
     *      Строка, которая будет записана в лог в качестве ошибки.
     *      Строка должна оканчиваться на нуль-терминатор!
     * 
     * @throws null_pointer_exception
     *      Если msg равно nullptr;
     */
    void error(const char* msg);
    
    /**
     * Записывает строку с отметкой исключения.
     * 
     * @param msg
     *      Строка, которая будет записана в лог в качестве исключения.
     */
    void except(const throwable&);
private:
    /**
     * @internal
     *      Сохраняет сообщение в выходной поток.
     *      Если выходной поток равен null, сообщение будет записано в tc::system::tsprintf
     * 
     * @param lvl
     *      Уровень сообщения.
     * 
     * @param mgs
     *      Сообщение лога.
     * 
     * @throws null_pointer_exception
     *      Если msg равно nullptr.
     */
    void message(level::elevel lvl, const char* msg);    
    
    logger(const logger&)               = delete;
    logger& operator= (const logger&)   = delete;
};

} //namespace log
} //namespace tc

#endif//JSTD_CPP_LANG_LOGGING_LOGGER_H