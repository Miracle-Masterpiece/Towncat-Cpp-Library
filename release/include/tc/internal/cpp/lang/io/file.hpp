#ifndef JSTD_CPP_LANG_IO_FILE_H
#define JSTD_CPP_LANG_IO_FILE_H
#include <tc/internal/cpp/lang/array.hpp>
#include <tc/internal/cpp/lang/types.hpp>
#include <tc/internal/cpp/lang/string.hpp>
#include <tc/internal/cpp/lang/io/file_filter.hpp>
#include <tc/string.hpp>
#include <cstdint>

namespace tc
{

class file {
    string m_path;
public:
    /**
     * 
     */
    file(tca::allocator* alloc = tca::get_default_allocator());
    
    /**
     * 
     */
    file(const tc::string& path, tca::allocator* alloc = tca::get_default_allocator());
    
    /**
     * 
     */
    file(const char* path, tca::allocator* alloc = tca::get_default_allocator());
    
    /**
     * 
     */
    file(const file&);
    
    /**
     * 
     */
    file(file&&);
    
    /**
     * 
     */
    file& operator= (const file&);
    
    /**
     * 
     */
    file& operator= (file&&);
    
    /**
     * 
     */
    ~file();
    
    /**
     * Проверяет существование файла или каталога.
     * @return true - если файл или каталог существует, иначе false.
     */
    bool exists() const;

    /**
     * Проверяет, является ли текущий файл файлом.
     * 
     * @return 
     *      true - если файл является файлом, иначе false.
     */
    bool is_file() const;
    
    /**
     * Проверяет, является ли текущий файл директорией.
     * 
     * @return 
     *      true - если файл является директорией, иначе false.
     */
    bool is_dir() const;

    /**
     * Возвращает длину файла. (В байтах).
     * 
     * @remark 
     *      Для директорий всегда возвращается 0.
     * 
     * @return 
     *      Длина файла.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    std::uintmax_t length() const;

    /**
     * Возвращает значение последнего изменения файла (В миллисекундах).
     * 
     * @return 
     *      Значение последнего изменения в миллисекундах.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    timepoint last_modified() const;
    
    /**
     * Устанавливает значение последнего изменения файла (В миллисекундах).
     * 
     * @return 
     *      true - если операция произошла успешно, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool set_last_modified(uint64_t ms);

    /**
     * Является путь к этому файлу абсолютным.
     * @remark
     *      На Windows абсолютный путь всегда начинается с метки тома "A-Z:\\", например "C:\\"
     *      На Unix всегда с косой черты "/"
     * 
     * @return является ли путь абсолютным.
     */
    bool is_absolute_path() const;

    /**
     * Создаёт новый файл, описанный текущем путём.
     * 
     * @return 
     *      true - если файл создался, false - если файл уже существует.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     * 
     * @throw 
     *      io_exception - если произошла ошибка при создании файла.
     */
    bool create_new_file();

    /**
     * Создаёт директорию описанную текущим файлом.
     * 
     * @return 
     *      true - если директория создана, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool mkdir();

    /**
     * Создаёт директорию, и родительские поддиректории, описанные текущим файлом.
     * 
     * @return 
     *      true - если директория создана вместе со всеми поддиректориями, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool mkdirs();

    /**
     * Удаляет файл или директорию описанную текущим файлом.
     * 
     * @return 
     *      true - если файл или директория успешно удалены, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool remove();

    /**
     * Переименовывает файл описанным текущим файлом.
     * 
     * @param new_name
     *      UTF-8 строка с новым именем.
     * 
     * @param new_name_length
     *      Необязательный параметр, обозначающий длину строки.
     * 
     * @return 
     *      true - если файл успешно был переименован, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool rename_to(const char* new_name);

    /**
     * Может ли файл выполняться.
     * 
     * @return 
     *      true - если, файл может быть выполнен, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool can_execute() const;

    /**
     * Может ли файл читать.
     * 
     * @return true 
     *      Eсли, файл может быть прочтён, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool can_read() const;

    /**
     * Можно ли в файл записывать.
     * 
     * @return 
     *      true - если, в файл может быть выполнено запись, иначе false.
     * 
     * @throw seсurity_exception 
     *      Eсли доступ к файлу запрещён.
     */
    bool can_write() const;

    /**
     * Включает=отключает разрешение на выполнение файла, описанного этим файлом.
     * 
     * @param on_off 
     *      Разрешить или запретить выполнение файла.
     * 
     * @return 
     *      true - если операция произошла успешно, иначе false.
     * 
     * @throw seсurity_exception 
     *      Если доступ к файлу запрещён.
     */
    bool set_executable(bool on_off);
    
    /**
     * Включает=отключает разрешение на запись в файл, описанного этим файлом.
     * 
     * @param on_off 
     *      Разрешить или запретить запись в файл.
     * 
     * @return 
     *      true - если операция произошла успешно, иначе false.
     * 
     * @throw seсurity_exception 
     *      Если доступ к файлу запрещён.
     */
    bool set_writable(bool on_off);
    
    /**
     * Включает=отключает разрешение на чтение файла, описанного этим файлом.
     * 
     * @param on_off 
     *      Разрешить или запретить чтение файла.
     * 
     * @return 
     *      true - если операция произошла успешно, иначе false.
     * 
     * @throw 
     *      seсurity_exception - если доступ к файлу запрещён.
     */
    bool set_readable(bool on_off);

    /**
     * @return 
     *      Указатель на строку, содержащее значение пути.
     */
    const char* c_str() const;
    
    /**
     * Возвращает строку названия файла.
     */
    tc::string get_name(tca::allocator* = tca::get_default_allocator()) const;

    /**
     * Возвращает массив объектов файлов которые находятся в директории, описываемом этим файлом.
     * 
     * @param filter
     *      Фильтр для файлов.
     * 
     * @param allocator
     *      Распределитель памяти, который используется для выделения памяти под результирующий массив.
     * 
     * @return
     *      Массив файлов, который находятся в этой директории описываемым этим файлом, и файлы, которые прошли фильтр.
     */
    array<file> list_files(const file_filter& filter = accept_all_filter(), tca::allocator* allocator = tca::get_default_allocator()) const;
    
    /**
     * Возвращает объект файла, описывающий путь до папки с исполняемым файлом.
     * 
     * @return 
     *      Путь до папки с исполняемым файлом.
     */
    static file runtime_path(tca::allocator* alloc = tca::get_default_allocator());

    /**
     * 
     */
    static char path_separator();
    
    /**
     * Возвращает объект, описывающий родительский каталог.
     */
    file get_parent(tca::allocator* alloc = tca::get_default_allocator()) const;

    /**
     * Возвращает хеш-код для этого файла.
     */
    std::size_t hashcode() const;
    
    /**
     * Проверяет, эквивалентен ли передаваймый файл этому файлу.
     * 
     * @return
     *      true - если передаваемый файл равен этому файлу, иначе false.
     */
    bool equals(const file& f) const;

    /**
     * Возвращает нормализованный путь.
     * 
     * @return
     *      Нормализированный файл
     */
    file normalized() const;
};

}


#endif //JSTD_CPP_LANG_IO_FILE_H