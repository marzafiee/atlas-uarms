#pragma once
// Saves a transcript to a binary file and reads it back, so the registry
// can keep an official copy outside the database. Owner: Inez.
// Header only (every function is inline), so no extra .cpp to build.
// A small helper, like Money.h, so it is not drawn in the UML.
//
// C++ ideas this file shows:
//   binary file I/O        saveTranscriptFile, loadTranscriptFile
//   dynamic memory         ByteBuffer uses new[] and delete[]
//   shallow vs deep copy   ByteBuffer's copy constructor and operator=
//   pointers, references   ByteBuffer::data(), operator[], readValue(pos)
//   templates              writeValue<T>, readValue<T>
//   operator overloading   ByteBuffer operator[] and operator=,
//                          TranscriptRecord operator== and operator!=
//   exceptions             a missing or damaged file throws
// operator<< for a Transcript (a friend function) is in Transcript.h.
//
// What is in the file, in this order:
//   4 bytes  "UATR", so we know it is an Atlas UARMS transcript file
//   4 bytes  format version (1)
//   text     index number, full name, programme
//   8 bytes  CGPA (a double), 8 bytes units earned (a double)
//   text     degree class, the printed transcript
// Each text is stored as a 4-byte length, then its characters.

#include "../common/Exceptions.h"
#include "Transcript.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>
#include <type_traits>
#include <utility>

namespace uarms {
namespace binary {

// A block of bytes on the heap (dynamic memory). It owns that memory, so
// it follows the rule of three: copy constructor, copy assignment and
// destructor.
//
// Why: the copy C++ writes by default is SHALLOW. It copies only the
// pointer, so two buffers would share one block of memory, and the
// second destructor would delete it again (a crash). The two copy
// functions below make a DEEP copy instead: the copy gets its own memory
// holding the same bytes.
class ByteBuffer {
  public:
    ByteBuffer() = default;

    // size bytes, all 0
    explicit ByteBuffer(std::size_t size)
        : data_(size > 0 ? new unsigned char[size]() : nullptr), size_(size) {}

    // Deep copy: new memory, then the bytes are copied into it.
    ByteBuffer(const ByteBuffer& other)
        : data_(other.size_ > 0 ? new unsigned char[other.size_] : nullptr),
          size_(other.size_) {
        if (size_ > 0) {
            std::memcpy(data_, other.data_, size_);
        }
    }

    // Deep copy for a = b. It copies first and then swaps, so a = a is
    // safe and a stays as it was if new[] fails.
    ByteBuffer& operator=(const ByteBuffer& other) {
        if (this != &other) {
            ByteBuffer copy(other);
            swap(copy);
        } // copy now holds the old memory and frees it here
        return *this;
    }

    ~ByteBuffer() { delete[] data_; }

    // Adds count bytes at the end: bigger memory, copy, free the old one.
    void append(const void* bytes, std::size_t count) {
        if (count == 0) {
            return;
        }
        unsigned char* bigger = new unsigned char[size_ + count];
        if (size_ > 0) {
            std::memcpy(bigger, data_, size_);
        }
        std::memcpy(bigger + size_, bytes, count);
        delete[] data_;
        data_ = bigger;
        size_ += count;
    }

    unsigned char* data() { return data_; }
    const unsigned char* data() const { return data_; }
    std::size_t size() const { return size_; }

    // buffer[i] is a reference to byte i, so buffer[i] = 'Z' changes it.
    unsigned char& operator[](std::size_t i) { return data_[i]; }
    const unsigned char& operator[](std::size_t i) const { return data_[i]; }

  private:
    void swap(ByteBuffer& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
    }

    unsigned char* data_ = nullptr; // owned: freed in the destructor
    std::size_t size_ = 0;
};

// Adds the bytes of a plain value (int, double...) at the end.
template <typename T> void writeValue(ByteBuffer& out, const T& value) {
    static_assert(std::is_trivially_copyable<T>::value,
                  "writeValue copies raw bytes, so T must be a plain value");
    out.append(&value, sizeof(T));
}

// Reads a plain value at position pos and moves pos past it. pos is a
// reference, so the caller's position moves too.
template <typename T> T readValue(const ByteBuffer& in, std::size_t& pos) {
    static_assert(std::is_trivially_copyable<T>::value,
                  "readValue copies raw bytes, so T must be a plain value");
    if (pos + sizeof(T) > in.size()) {
        throw ValidationError("The transcript file is damaged: it ends too early.");
    }
    T value{};
    std::memcpy(&value, in.data() + pos, sizeof(T)); // pointer + offset
    pos += sizeof(T);
    return value;
}

// Text: its length first, then its characters.
inline void writeText(ByteBuffer& out, const std::string& text) {
    writeValue(out, static_cast<std::uint32_t>(text.size()));
    out.append(text.data(), text.size());
}

inline std::string readText(const ByteBuffer& in, std::size_t& pos) {
    const std::uint32_t length = readValue<std::uint32_t>(in, pos);
    if (pos + length > in.size()) {
        throw ValidationError("The transcript file is damaged: it ends too early.");
    }
    const char* start = reinterpret_cast<const char*>(in.data() + pos);
    pos += length;
    return std::string(start, length);
}

inline constexpr char kTranscriptMagic[4] = {'U', 'A', 'T', 'R'};
inline constexpr std::uint32_t kTranscriptVersion = 1;

} // namespace binary

// What a transcript file holds.
struct TranscriptRecord {
    std::string indexNumber;
    std::string studentName;
    std::string programmeName;
    double gpa = 0.0;
    double creditsEarned = 0.0;
    std::string degreeClass; // "" below every class
    std::string text;        // the printed transcript
};

// Two records are equal when every field is equal. The doubles come back
// from the file bit for bit, so == is exact here.
inline bool operator==(const TranscriptRecord& a, const TranscriptRecord& b) {
    return a.indexNumber == b.indexNumber && a.studentName == b.studentName &&
           a.programmeName == b.programmeName && a.gpa == b.gpa &&
           a.creditsEarned == b.creditsEarned && a.degreeClass == b.degreeClass &&
           a.text == b.text;
}

inline bool operator!=(const TranscriptRecord& a, const TranscriptRecord& b) {
    return !(a == b);
}

// The record for a transcript (what saveTranscriptFile writes).
inline TranscriptRecord toRecord(const Transcript& transcript) {
    TranscriptRecord record;
    record.indexNumber = transcript.student().indexNumber();
    record.studentName = transcript.student().fullName();
    record.programmeName = transcript.programmeName();
    record.gpa = transcript.gpa();
    record.creditsEarned = transcript.creditsEarned();
    record.degreeClass = transcript.degreeClass();
    record.text = transcript.print();
    return record;
}

// Writes the transcript to path as a binary file (replacing an old one).
inline void saveTranscriptFile(const Transcript& transcript, const std::string& path) {
    const TranscriptRecord record = toRecord(transcript);

    binary::ByteBuffer bytes;
    bytes.append(binary::kTranscriptMagic, sizeof(binary::kTranscriptMagic));
    binary::writeValue(bytes, binary::kTranscriptVersion);
    binary::writeText(bytes, record.indexNumber);
    binary::writeText(bytes, record.studentName);
    binary::writeText(bytes, record.programmeName);
    binary::writeValue(bytes, record.gpa);
    binary::writeValue(bytes, record.creditsEarned);
    binary::writeText(bytes, record.degreeClass);
    binary::writeText(bytes, record.text);

    // ios::binary writes the bytes exactly as they are (Windows would
    // otherwise turn every "\n" into "\r\n").
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file) {
        throw UarmsException("Could not create the file " + path);
    }
    file.write(reinterpret_cast<const char*>(bytes.data()),
               static_cast<std::streamsize>(bytes.size()));
    if (!file) {
        throw UarmsException("Could not write the file " + path);
    }
}

// Reads a file made by saveTranscriptFile. Throws NotFoundError if the
// file cannot be opened, and ValidationError if it is not a transcript
// file or is damaged.
inline TranscriptRecord loadTranscriptFile(const std::string& path) {
    // ios::ate opens the file at its end, so tellg() gives its size.
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw NotFoundError("Could not open the file " + path);
    }
    const std::streamoff size = file.tellg();
    if (size < 8) { // shorter than "UATR" + version
        throw ValidationError("This is not an Atlas UARMS transcript file: " + path);
    }

    binary::ByteBuffer bytes(static_cast<std::size_t>(size));
    file.seekg(0);
    if (!file.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(size))) {
        throw UarmsException("Could not read the file " + path);
    }

    if (std::memcmp(bytes.data(), binary::kTranscriptMagic, sizeof(binary::kTranscriptMagic)) !=
        0) {
        throw ValidationError("This is not an Atlas UARMS transcript file: " + path);
    }
    std::size_t pos = sizeof(binary::kTranscriptMagic);
    if (binary::readValue<std::uint32_t>(bytes, pos) != binary::kTranscriptVersion) {
        throw ValidationError("This transcript file has a format this version cannot read.");
    }

    TranscriptRecord record;
    record.indexNumber = binary::readText(bytes, pos);
    record.studentName = binary::readText(bytes, pos);
    record.programmeName = binary::readText(bytes, pos);
    record.gpa = binary::readValue<double>(bytes, pos);
    record.creditsEarned = binary::readValue<double>(bytes, pos);
    record.degreeClass = binary::readText(bytes, pos);
    record.text = binary::readText(bytes, pos);
    return record;
}

} // namespace uarms
