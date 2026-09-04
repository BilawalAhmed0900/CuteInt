//
// Created by bi.ahmed on 21/08/2026.
//

#ifndef CUTEINT_CUTEINT_H
#define CUTEINT_CUTEINT_H

#include <cstdint>
#include <array>
#include <string>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <optional>

#ifdef DEBUG
static constexpr int32_t MAX_NUMBER_OF_PORTIONS = 16;
#else
static constexpr int32_t MAX_NUMBER_OF_PORTIONS = 4096;
#endif

static constexpr int32_t PORTION_MODULO = 1000000000;

namespace {
    constexpr int CountDigit(uint32_t val) {
        if (val == 0) {
            return 1;
        }

        int iNumDigit = 0;
        while (val > 0) {
            ++iNumDigit;
            val /= 10;
        }
        return iNumDigit;
    }
}

template <size_t N = MAX_NUMBER_OF_PORTIONS>
class CuteInt {
public:
    constexpr CuteInt();

    template <typename T, typename = typename std::enable_if<std::is_integral_v<T> && !std::is_same_v<T, bool>>::type>
    explicit constexpr CuteInt(T val);

    template <size_t N2, typename = std::enable_if<N >= N2>::type>
    constexpr explicit CuteInt(const CuteInt<N2> &);

    constexpr CuteInt(CuteInt &&) noexcept(std::is_nothrow_move_constructible_v<decltype(vPortions)>);

    template <size_t N2, typename = std::enable_if<N >= N2>::type>
    constexpr CuteInt &operator=(const CuteInt<N2> &);

    constexpr CuteInt &operator=(CuteInt &&) noexcept(std::is_nothrow_move_constructible_v<decltype(vPortions)>);

    template <typename T, typename = typename std::enable_if<std::is_integral_v<T> && std::is_signed_v<T> && !std::is_same_v<T, bool>>::type>
    constexpr bool ToInt(T &result) const noexcept;

    template <typename T, typename = typename std::enable_if<std::is_integral_v<T> && std::is_unsigned_v<T> && !std::is_same_v<T, bool>>::type>
    constexpr bool ToUInt(T &result) const noexcept;

    static constexpr std::optional<CuteInt<N>> FromString(std::string_view val);
    [[nodiscard]] std::string ToString() const;
private:
    std::array<uint32_t, N> vPortions;
    bool bIsNegative;
};

template <size_t N>
constexpr CuteInt<N>::CuteInt() : vPortions{0}, bIsNegative(false) {

}

template <size_t N>
template<typename T, typename>
constexpr CuteInt<N>::CuteInt(const T val) : CuteInt() {
    using UnsignedT = typename std::make_unsigned<T>::type;

    UnsignedT unsignedVal;
    if (val < 0) {
        bIsNegative = true;
        unsignedVal = static_cast<UnsignedT>(0) - static_cast<UnsignedT>(val);
    } else {
        unsignedVal = val;
    }

    size_t index = vPortions.size() - 1;
    while (unsignedVal > 0) {
        vPortions[index] = (unsignedVal % PORTION_MODULO);
        unsignedVal /= PORTION_MODULO;

        if (index == 0 && unsignedVal > 0) [[unlikely]] {
            // will we ever have such low PORTIONS that this happens?
            throw std::invalid_argument("MAX_NUMBER_OF_PORTIONS too low");
        }
        --index;
    }
}

template <size_t N>
template <size_t N2, typename>
constexpr CuteInt<N>::CuteInt(const CuteInt<N2> &rhs) : vPortions{0}, bIsNegative(rhs.bIsNegative) {
    std::copy(rhs.vPortions.begin(), rhs.vPortions.end(), vPortions.begin() + (vPortions.size() - rhs.vPortions.size()));
}

template <size_t N>
template <size_t N2, typename>
constexpr CuteInt<N> &CuteInt<N>::operator=(const CuteInt<N2> &rhs) {
    if (this == &rhs) {
        return *this;
    }

    bIsNegative = rhs.vPortions;
    if (vPortions.size() > rhs.vPortions.size())
        std::fill(vPortions.begin(), vPortions.begin() + (vPortions.size() - rhs.vPortions.size()) - 1, 0);
    std::copy(rhs.vPortions.begin(), rhs.vPortions.end(), vPortions.begin() + (vPortions.size() - rhs.vPortions.size()));
}

template <size_t N>
constexpr CuteInt<N> &CuteInt<N>::operator=(CuteInt<N> &&) noexcept(std::is_nothrow_move_constructible_v<decltype(vPortions)>) = default;

template <size_t N>
constexpr CuteInt<N>::CuteInt(CuteInt<N> &&) noexcept(std::is_nothrow_move_constructible_v<decltype(vPortions)>) = default;

template<size_t N>
constexpr std::optional<CuteInt<N>> CuteInt<N>::FromString(std::string_view val) {
    for (const char c : val) {
        if (!(c >= '0' && c <= '9') && c != '-') {
            return std::nullopt;
        }
    }

    bool bIsNegative = (!val.empty() && val.front() == '-');
    if (bIsNegative) {
        val.remove_prefix(1);
    }
    while (!val.empty() && val.front() == '0') {
        val.remove_prefix(1);
    }

    if (val.empty()) {
        return std::make_optional<CuteInt<N>>();
    }

    CuteInt<N> result;
    result.bIsNegative = bIsNegative;
    for (size_t i = 0; i < (val.size() / CountDigit(PORTION_MODULO - 1)) + 1; ++i) {
        if (i >= result.vPortions.size()) {
            // will we ever have such low PORTIONS that this happens?
            throw std::invalid_argument("MAX_NUMBER_OF_PORTIONS too low");
        }
        const int64_t leftIndex = static_cast<int64_t>(val.size()) - (i * CountDigit(PORTION_MODULO - 1));
        int64_t rightIndex = static_cast<int64_t>(leftIndex) - CountDigit(PORTION_MODULO - 1);
        if (rightIndex < 0) {
            rightIndex = 0;
        }
        for (int64_t j = rightIndex; j < leftIndex; ++j) {
            result.vPortions[result.vPortions.size() - i - 1] *= 10;
            result.vPortions[result.vPortions.size() - i - 1] += val.at(j) - '0';
        }
    }
    return result;
}

template <size_t N>
template<typename T, typename>
constexpr bool CuteInt<N>::ToInt(T &result) const noexcept {
    using UnsignedT = typename std::make_unsigned<T>::type;

    // something fancy going-on here
    constexpr bool is2sComplement = std::numeric_limits<T>::min() != -std::numeric_limits<T>::max();
    constexpr UnsignedT MinAbsTAsUnsignedT = static_cast<UnsignedT>(std::numeric_limits<T>::min()) + (is2sComplement ? 1 : 0);

    T oldResult = result;
    UnsignedT unsignedResult = 0;
    for (uint32_t iPortion : vPortions) {
        unsignedResult *= static_cast<UnsignedT>(PORTION_MODULO);
        unsignedResult += static_cast<UnsignedT>(iPortion);
        if ((!bIsNegative && unsignedResult > std::numeric_limits<T>::max()) ||
                (bIsNegative && unsignedResult > MinAbsTAsUnsignedT)) {
            result = oldResult;
            return false;
        }
    }

    result = static_cast<T>(unsignedResult);
    if (bIsNegative)
        result = -result;
    return true;
}

template <size_t N>
template<typename T, typename>
constexpr bool CuteInt<N>::ToUInt(T &result) const noexcept {
    if (bIsNegative) {
        return false;
    }

    result = 0;
    T oldResult = result;
    T previousResult = 0;
    for (uint32_t iPortion : vPortions) {
        previousResult = result;
        result *= static_cast<T>(PORTION_MODULO);
        result += static_cast<T>(iPortion);
        if (result < previousResult) {
            result = oldResult;
            return false;
        }
    }

    return true;
}

template <size_t N>
std::string CuteInt<N>::ToString() const {
    bool bAllEmpty =
            std::all_of(vPortions.begin(), vPortions.end(), [](uint32_t iPortion) { return iPortion == 0; });
    if (bAllEmpty) {
        return {"0"};
    }

    std::ostringstream oss;
    if (bIsNegative) {
        oss << "-";
    }

    auto it =
            std::find_if(vPortions.begin(), vPortions.end(), [](uint32_t iPortion) { return iPortion != 0; });
    const auto saveIt = it;
    while (it != vPortions.end()) {
        std::ios init(nullptr);
        init.copyfmt(oss);
        if (it != saveIt) {
            constexpr int iHowMuchSetWNeeded = CountDigit(PORTION_MODULO - 1);
            oss << std::right << std::setfill('0') << std::setw(iHowMuchSetWNeeded);
        }
        oss << *it;
        oss.copyfmt(init);
        ++it;
    }
#ifdef DEBUG
    std::string result = oss.str();
#endif
    return oss.str();
}

#endif //CUTEINT_CUTEINT_H
