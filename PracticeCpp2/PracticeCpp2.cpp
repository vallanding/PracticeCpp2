#include <tuple>
#include <optional>
#include <iostream>
#include <string>

template<typename T>
struct to_optional {
    using type = std::optional<T>;
};

template<typename T>
struct to_optional<std::optional<T>> {
    using type = std::optional<T>;
};

template<typename T>
using to_optional_t = typename to_optional<T>::type;

template<typename... Types>
struct tuple_to_optional {
    using type = std::tuple<to_optional_t<Types>...>;
};

template<typename Tuple>
struct tuple_to_optional_impl;

template<typename... Types>
struct tuple_to_optional_impl<std::tuple<Types...>> {
    using type = std::tuple<to_optional_t<Types>...>;
};

template<typename Tuple>
using tuple_to_optional_t = typename tuple_to_optional_impl<Tuple>::type;

int main() {
    setlocale(LC_ALL, "Russian");
    // Создаем реальные объекты преобразованных типов
    tuple_to_optional_t<std::tuple<int, double>> obj1;
    tuple_to_optional_t<std::tuple<int, std::optional<double>>> obj2;
    tuple_to_optional_t<std::tuple<std::string, bool>> obj3;
    tuple_to_optional_t<std::tuple<std::string, bool>> obj4;

    std::cout << "Объекты созданы - преобразование работает!\n";
    std::cout << "Типы: tuple<optional<int>, optional<double>>\n";
    std::cout << "Типы: tuple<optional<int>, optional<double>>\n";
    std::cout << "Типы: tuple<optional<string>, optional<bool>>\n";

    // Присваиваем значения чтобы показать что типы правильные
    std::get<0>(obj1) = 5;
    std::get<1>(obj1) = 3.14;

    std::get<0>(obj2) = 10;
    std::get<1>(obj2) = 2.71;

    std::get<0>(obj3) = "hello";
    std::get<1>(obj3) = true;

    std::get<0>(obj4) = std::nullopt;
    std::get<0>(obj4) = std::nullopt;


    // Докажем что optional<double> остался optional<double>
    using Original = std::tuple<int, std::optional<double>>;
    using Transformed = tuple_to_optional_t<Original>;

    // Проверяем типы:
    std::cout << "Тип элемента 0: " << typeid(std::tuple_element_t<0, Transformed>).name() << std::endl;
    std::cout << "Тип элемента 1: " << typeid(std::tuple_element_t<1, Transformed>).name() << std::endl;

    // Если бы преобразовалось, тип элемента 1 был бы: optional<optional<double>>
    // Но он остался: optional<double>


    // ДОКАЗЫВАЕМ что можем использовать nullopt
    std::get<0>(obj1) = std::nullopt;
    std::get<1>(obj2) = std::nullopt;

    std::cout << "\nПРОВЕРКА NULLOPT:\n";
    std::cout << "obj1[0] имеет значение: " << std::get<0>(obj1).has_value() << std::endl;
    std::cout << "obj2[1] имеет значение: " << std::get<1>(obj2).has_value() << std::endl;

    // Возвращаем значения
    std::get<0>(obj1) = 999;
    std::cout << "obj1[0] после возврата значения: " << std::get<0>(obj1).value() << std::endl;
    std::cout << "\nЗначения присвоены - все работает корректно!\n";





    return 0;
}












