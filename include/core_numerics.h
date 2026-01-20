//
// Created by Benjamin Toro Leddihn
//

#ifndef CORE_NUMERIC_H
#define CORE_NUMERIC_H

#include <concepts>
#include <iterator>
#include <type_traits>
#include <cstddef>

namespace core_numeric {

    template <typename C>
    concept Iterable = requires(C c) {
        std::begin(c);
        std::end(c);
    };

    template <typename T>
    concept Addable = requires(T a, T b) {
        { a + b } -> std::same_as<T>;
    };

    template <typename T>
    concept Divisible = requires(T a, std::size_t n) {
        { a / n } -> std::same_as<T>;
    };

    template <typename T>
    concept Numeric =
        std::default_initializable<T> &&
        Addable<T> &&
        requires(T a, T b) {
            { a - b } -> std::same_as<T>;
            { a * b } -> std::same_as<T>;
            { a < b } -> std::convertible_to<bool>;
        };

    class CoreNumeric {
    private:
        template <Iterable C>
        static std::size_t count_elements(const C& container) {
            std::size_t count = 0;
            for (const auto& _ : container) { (void)_; ++count; }
            return count;
        }

    public:
        template <Iterable C>
        requires Numeric<std::iter_value_t<decltype(std::begin(std::declval<C&>()))>>
        static auto sum(const C& container) {
            using T = std::iter_value_t<decltype(std::begin(container))>;
            T result{};
            for (const auto& value : container) result = result + value;
            return result;
        }

        template <Iterable C>
        requires Numeric<std::iter_value_t<decltype(std::begin(std::declval<C&>()))>>
        static auto mean(const C& container) {
            using T = std::iter_value_t<decltype(std::begin(container))>;
            const std::size_t n = count_elements(container);

            if constexpr (std::is_integral_v<T>) {
                const T total = sum(container);
                return static_cast<double>(total) / static_cast<double>(n);
            } else {
                static_assert(Divisible<T>, "mean: el tipo debe soportar T / size_t -> T");
                const T total = sum(container);
                return total / n;
            }
        }

        template <Iterable C>
        requires Numeric<std::iter_value_t<decltype(std::begin(std::declval<C&>()))>>
        static auto variance(const C& container) {
            using T = std::iter_value_t<decltype(std::begin(container))>;
            using R = decltype(mean(container));

            const std::size_t n = count_elements(container);
            const R m = static_cast<R>(mean(container));

            R acc{};
            for (const auto& x : container) {
                const R dx = static_cast<R>(x) - m;
                acc = acc + (dx * dx);
            }

            if constexpr (std::is_integral_v<T>) return acc / static_cast<double>(n);
            else return acc / n;
        }

        template <Iterable C>
        requires Numeric<std::iter_value_t<decltype(std::begin(std::declval<C&>()))>>
        static auto max(const C& container) {
            auto it = std::begin(container);
            auto last = std::end(container);

            using T = std::iter_value_t<decltype(std::begin(container))>;
            T best = *it;
            ++it;

            for (; it != last; ++it) if (best < *it) best = *it;
            return best;
        }

        template <Iterable C, typename F>
        requires std::invocable<F, std::iter_value_t<decltype(std::begin(std::declval<C&>()))>>
        static auto transform_reduce(const C& container, F func) {
            using InT = std::iter_value_t<decltype(std::begin(container))>;
            using R = std::invoke_result_t<F, InT>;

            static_assert(std::default_initializable<R>, "transform_reduce: R debe ser default_initializable");
            static_assert(Addable<R>, "transform_reduce: R debe ser Addable");

            R result{};
            for (const auto& x : container) result = result + func(x);
            return result;
        }


        template <typename... Ts>
        requires (sizeof...(Ts) > 0)
        static auto sum_variadic(Ts... xs) {
            using T = std::common_type_t<Ts...>;
            static_assert(Numeric<T>, "sum_variadic: tipo comun debe ser Numeric");
            return (static_cast<T>(xs) + ...);
        }

        template <typename... Ts>
        requires (sizeof...(Ts) > 0)
        static auto mean_variadic(Ts... xs) {
            using T = std::common_type_t<Ts...>;
            static_assert(Numeric<T>, "mean_variadic: tipo comun debe ser Numeric");

            constexpr std::size_t n = sizeof...(Ts);
            const auto total = sum_variadic(xs...);

            if constexpr (std::is_integral_v<T>) return static_cast<double>(total) / static_cast<double>(n);
            else {
                static_assert(Divisible<T>, "mean_variadic: T debe soportar / size_t -> T");
                return total / n;
            }
        }

        template <typename... Ts>
        requires (sizeof...(Ts) > 0)
        static auto variance_variadic(Ts... xs) {
            using T = std::common_type_t<Ts...>;
            static_assert(Numeric<T>, "variance_variadic: tipo comun debe ser Numeric");

            constexpr std::size_t n = sizeof...(Ts);
            const auto m = mean_variadic(xs...);
            using R = decltype(m);

            const R acc = (((static_cast<R>(xs) - static_cast<R>(m)) *
                            (static_cast<R>(xs) - static_cast<R>(m))) + ...);

            if constexpr (std::is_integral_v<T>) return acc / static_cast<double>(n);
            else return acc / static_cast<R>(n);
        }

        template <typename T0, typename... Ts>
        static auto max_variadic(T0 x0, Ts... xs) {
            using T = std::common_type_t<T0, Ts...>;
            static_assert(Numeric<T>, "max_variadic: tipo comun debe ser Numeric");

            T best = static_cast<T>(x0);
            ((best = (best < static_cast<T>(xs) ? static_cast<T>(xs) : best)), ...);
            return best;
        }
    };

}

#endif // CORE_NUMERIC_H
