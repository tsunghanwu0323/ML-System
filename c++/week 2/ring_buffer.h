#include <array>
#include <concepts>
#include <type_traits>

template <typename T>
concept Arithmetic = std::is_arithmetic_v<T>;

template <Arithmetic T, std::size_t N>
    requires(N > 0)
class RingBuffer {
  private:
    /* data */
    std::array<T, N> data_{};
    std::size_t head_ = 0;
    std::size_t count_ = 0;

  public:
    void push(T value) {
        data_[head_] = value;
        head_ = (head_ + 1) % N;
        if (count_ < N)
            ++count_;
    }

    T operator[](std::size_t index) {
        if (index > count_)
            throw std::out_of_range("RingBuffer index");
        const std::size_t oldest = (head_ + N - count_) % N;
        return (data_[(oldest + index) % N]);
    }

    std::size_t size() const { return count_; }
    static constexpr std::size_t capacity() { return N; }
};