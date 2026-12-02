#pragma once

#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace lab4 {

class Student
{
private:
    std::string name_;
    double averageGrade_;

public:
    Student(std::string name, double averageGrade)
        : name_(std::move(name)), averageGrade_(averageGrade)
    {
        if (name_.empty()) {
            throw std::invalid_argument("Student name cannot be empty");
        }

        if (averageGrade_ < 0.0 || averageGrade_ > 10.0) {
            throw std::invalid_argument("Average grade must be between 0 and 10");
        }
    }

    const std::string& name() const
    {
        return name_;
    }

    double averageGrade() const
    {
        return averageGrade_;
    }

    // Сначала сравниваем средний балл, при равенстве — имя студента.
    bool operator<(const Student& other) const
    {
        if (averageGrade_ != other.averageGrade_) {
            return averageGrade_ < other.averageGrade_;
        }

        return name_ < other.name_;
    }

    bool operator==(const Student& other) const
    {
        return name_ == other.name_ && averageGrade_ == other.averageGrade_;
    }

    friend std::ostream& operator<<(std::ostream& output, const Student& student)
    {
        output << student.name_ << " (" << student.averageGrade_ << ")";
        return output;
    }
};

} // namespace lab4