#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

class SensorBuffer {
  private:
    /* data */
    double* data_;
    std::size_t capacity_;
    std::size_t count_;

  public:
    explicit SensorBuffer(std::size_t capacity)
        : data_(new double[capacity]), capacity_(capacity), count_(0) {
        std::puts("  [ctor]");
    }
    ~SensorBuffer() { delete[] data_; }

    // copy 建構：深複製
    SensorBuffer(const SensorBuffer& other)
        : data_(new double[other.capacity_]), capacity_(other.capacity_), count_(other.count_) {
        std::copy(other.data_, other.data_ + other.count_, data_);
        std::puts("  [copy ctor]");
    }

    // copy 指派：copy-and-swap，自我指派安全且有強例外保證
    SensorBuffer& operator=(const SensorBuffer& other) {
        std::puts("  [copy assign]");
        SensorBuffer tmp(other);
        swap(tmp);

        return *this;
    }

    // move 建構：接管資源，把來源清空；noexcept 讓 vector 擴容時選擇 move
    SensorBuffer(SensorBuffer&& other) noexcept
        : data_(std::exchange(other.data_, nullptr)), capacity_(std::exchange(other.capacity_, 0)),
          count_(std::exchange(other.count_, 0)) {
        std::puts("  [move ctor]");
    }

    // move 指派
    SensorBuffer& operator=(SensorBuffer&& other) noexcept {
        std::puts("  [move assign]");
        if (this != &other) {
            delete[] data_;
            data_ = std::exchange(other.data_, nullptr);
            capacity_ = std::exchange(other.capacity_, 0);
            count_ = std::exchange(other.count_, 0);
        }
        return *this;
    }

    void push(double value) {
        if (count_ == capacity_)
            throw std::length_error("SensorBuffer is full");
        data_[count_++] = value;
    }

    double operator[](std::size_t i) {
        if (i >= count_)
            throw std::out_of_range("SensorBuffer index");
        return data_[i];
    }

    void swap(SensorBuffer& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(capacity_, other.capacity_);
        std::swap(count_, other.count_);
    }

    std::size_t size() const { return count_; }
    bool empty() const { return data_ == nullptr || count_ == 0; }
    bool owns_memory() const { return data_ != nullptr; }
};