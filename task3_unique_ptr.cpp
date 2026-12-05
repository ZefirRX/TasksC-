#include <iostream>
#include <string>

template <typename T>
class unique_pointer
{
public:
    explicit unique_pointer(T* ptr) : ptr_(ptr) {}

    // Копирование запрещено: владелец должен быть только один
    unique_pointer(const unique_pointer&) = delete;
    unique_pointer& operator=(const unique_pointer&) = delete;

    ~unique_pointer() { delete ptr_; }

    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }

    // Отказывается от владения и возвращает сырой указатель
    T* release()
    {
        T* tmp = ptr_;
        ptr_ = nullptr;
        return tmp;
    }

private:
    T* ptr_;
};

int main()
{
    unique_pointer<std::string> p(new std::string("hello"));
    std::cout << *p << std::endl;
    std::cout << p->size() << std::endl;

    // unique_pointer<std::string> q = p; // ошибка компиляции
    // unique_pointer<std::string> r(new std::string("x")); r = p; // ошибка компиляции

    std::string* raw = p.release(); // теперь удалять нужно вручную
    std::cout << *raw << std::endl;
    delete raw;
    return 0;
}
