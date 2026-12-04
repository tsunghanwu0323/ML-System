#include <cstddef>
#include <stdexcept>
#include <vector>

class SensorBuffer {
  private:
    /* data */
    double* data_;
    std::size_t capacity_;
    std::size_t count_;

  public:
    explicit SensorBuffer(std::size_t capacity)
        : data_(new double[capacity]), capacity_(capacity), count_(0) {}
    ~SensorBuffer() { delete[] data_; }

    void push(double value) {
        if (count_ == capacity_)
            throw std::length_error("SensorBuffer is full");
        data_[count_++] = value;
    }
};

int main(int argc, char const* argv[]) {
    std::vector<SensorBuffer> buffers;
    buffers.push_back(SensorBuffer(3));
    buffers[0].push(1.0);

    return 0;
}
