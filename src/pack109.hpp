#include <vector>
#include <stdio.h>
#include <cstring>
#include <arpa/inet.h>
#include <string>


#ifndef PACK109_HPP
#define PACK109_HPP

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;
typedef signed char i8;
typedef signed int i32;
typedef signed long i64;
typedef float f32;
typedef double f64;
typedef std::vector<u8> vec;
typedef std::string string;

#define PACK109_TRUE  0xa0
#define PACK109_FALSE 0xa1
#define PACK109_U8    0xa2
#define PACK109_U32   0xa3
#define PACK109_U64   0xa4
#define PACK109_I8    0xa5
#define PACK109_I32   0xa6
#define PACK109_I64   0xa7
#define PACK109_F32   0xa8
#define PACK109_F64   0xa9
#define PACK109_S8    0xaa
#define PACK109_S16   0xab
#define PACK109_A8    0xac
#define PACK109_A16   0xad
#define PACK109_M8    0xae
#define PACK109_M16   0xaf

struct File {
  
  string name;
  std::vector<u8> bytes;
};

struct Request {
  
  string name;
  
};

namespace pack109 {
    vec serialize(u8 item);
  u8 deserialize_u8(vec bytes);

  // Strings

  vec serialize(string item);
  string deserialize_string(vec bytes);

  // Arrays
  vec serialize(std::vector<u8> item);
  std::vector<u8> deserialize_vec_u8(vec bytes);

  // Maps
  vec serialize(struct File item);
  struct File deserialize_file(vec bytes);

  vec serialize(struct Request item);
  struct Request deserialize_request(vec bytes);


}


using std::begin, std::end;
#define X8  256
#define X16 65536
#define MASK4 0x000000FF
#define MASK8 0x00000000000000FF

vec slice(vec& bytes, int vbegin, int vend) {
  auto start = bytes.begin() + vbegin;
  auto end = bytes.begin() + vend + 1;
  vec result(vend - vbegin + 1);
  copy(start, end, result.begin());
  return result;
}



// Serializing a u8 is simple: push the tag onto the vector, then the byte.
vec pack109::serialize(u8 item) {
  vec bytes;
  bytes.push_back(PACK109_U8);
  bytes.push_back(item);
  return bytes;
}

u8 pack109::deserialize_u8(vec bytes) {
  // To deserialize the u8, we need at least two bytes in the serialized
  // vector: one for the tag and one for the byte.
  if (bytes.size() < 2) {
    throw;
  }
  // Check for the correct tag
  if (bytes[0] == PACK109_U8) {
    // Directly return the byte. We can do this because the return type of the
    // function is the same as the contents of the vector: u8.
    return bytes[1];
  } else {
    // Throw if the tag is not a u8
    throw;
  }
}

vec pack109::serialize(string item) {
  vec bytes;
  if (item.size() < 256) {
    bytes.push_back(PACK109_S8);
    bytes.push_back((u8)item.size());
    // Push each byte of the string onto the vector
    for (int i = 0; i < item.size(); i++) {
      bytes.push_back(item[i]);
    }
  } else if (item.size() < 65536) {
    bytes.push_back(PACK109_S16);
    u32 string_length = (u32)item.size();
    // Push the first byte of the length onto the vector
    bytes.push_back((u8)(string_length >> 8));
    // Push the second byte of the length onto the vector 
    bytes.push_back((u8)(string_length));
    // Push each byte of the string onto the vector
    for (int i = 0; i < item.size(); i++) {
      bytes.push_back((u8)item[i]);
    }
  } else {
    throw;
  }
  return bytes;
}

string pack109::deserialize_string(vec bytes) {
  if(bytes.size() < 3) {
    throw;
  }
  string deserialized_string = "";
  if(bytes[0] == PACK109_S8) {
    // The string length is byte 1
    int string_length = bytes[1];
    // The string starts at byte 2
    for(int i = 2; i < (string_length + 2); i++) {
      deserialized_string += bytes[i];
    }
  }
  else if(bytes[0]==PACK109_S16) {
    // Reconstruct the string length from bytes 1 and 2
    int string_length = (bytes[1]<<8) | bytes[2];
    // The string starts at byte 3
    for(int i = 3; i < (string_length + 3); i++) {
      deserialized_string += bytes[i];
    }
  }
  return deserialized_string;
}

vec pack109::serialize(std::vector<u8> item) {
  vec bytes;
  if (item.size() < X8) {
    bytes.push_back(PACK109_A8);
    u8 size = (u8)item.size();
    bytes.push_back(size);
    for (int i = 0; i < item.size(); i++) {
      vec temp = serialize(item[i]);
      for (int j = 0; j < temp.size(); j++) {
        bytes.push_back(temp[j]);
      }
    }
  } else if (item.size() < X16) {
    bytes.push_back(PACK109_A16);
    u32 item_length = (u32)item.size();
    bytes.push_back((u8)(item_length >> 8));
    bytes.push_back((u8)(item_length));
    for (int i = 0; i < item.size(); i++) {
      vec elem = serialize(item[i]);
      bytes.insert(end(bytes), begin(elem), end(elem));
    }
  } else {
    throw;
  }
  return bytes;
}

std::vector<u8> pack109::deserialize_vec_u8(vec bytes) {
  if(bytes.size() < 3) {
    throw;
  }
  int el_size = 2;
  std::vector<u8> result;
  if(bytes[0] == PACK109_A8) {
    int size = el_size * bytes[1];
    for (int i = 2; i < (size + 2); i += el_size) {
      vec sub_vec = slice(bytes, i, i + el_size);
      u64 element = deserialize_u8(sub_vec);
      result.push_back(element);
    }
  } else if(bytes[0] == PACK109_A16) {
    int size = el_size * (((int)bytes[1])<<8 | (int)bytes[2]);
    for(int i = 2; i < (size + 2); i += el_size) {
      vec sub_vec = slice(bytes, i + 1, i + el_size);
      u64 element = deserialize_u8(sub_vec);
      result.push_back(element);
    }
  }
  return result;
}


vec pack109::serialize(struct File item) {
  vec bytes;
  bytes.push_back(PACK109_M8);
  bytes.push_back(0x1); // 1 k/v pair
  // The key is "Person"
  vec file = serialize(string("File"));
  bytes.insert(end(bytes), begin(file), end(file));
  // The value is an m8
  bytes.push_back(PACK109_M8);
  bytes.push_back(0x2); // 3 k/v pairs
  // k/v 1 is "name"
  vec namek = serialize(string("name"));
  bytes.insert(end(bytes), begin(namek), end(namek));
  vec namev = serialize(item.name);
  bytes.insert(end(bytes), begin(namev), end(namev));
  // k/v 2 is "height"
  vec bytesk = serialize(string("bytes"));
  bytes.insert(end(bytes), begin(bytesk), end(bytesk));
  vec bytesv = serialize(item.bytes);
  bytes.insert(end(bytes), begin(bytesv), end(bytesv));
  
  return bytes;
}

struct File pack109::deserialize_file(vec bytes) {
  if (bytes.size() < 10) {
    throw;
  }
  vec file_slice = slice(bytes, 2, 7);
  string file_string = deserialize_string(file_slice);
  if (file_string != "File") {
    throw;
  }
  u8 name_len = bytes[17];
  vec namev = slice(bytes, 16, 16+name_len+1);
  string name = deserialize_string(namev);
  vec bytesv = slice(bytes, 17+name_len+8, bytes.size()-1);
  std::vector<u8> vec=deserialize_vec_u8(bytesv);
  
  struct File deserialized_file = {name,vec};
  return deserialized_file;
}


vec pack109::serialize(struct Request item) {
  vec bytes;
  bytes.push_back(PACK109_M8);
  bytes.push_back(0x1); // 1 k/v pair
  // The key is "Person"
  vec file = serialize(string("Request"));
  bytes.insert(end(bytes), begin(file), end(file));
  // The value is an m8
  bytes.push_back(PACK109_M8);
  bytes.push_back(0x1); // 3 k/v pairs
  // k/v 1 is "name"
  vec namek = serialize(string("name"));
  bytes.insert(end(bytes), begin(namek), end(namek));
  vec namev = serialize(item.name);
  bytes.insert(end(bytes), begin(namev), end(namev));
  
  
  return bytes;
}

struct Request pack109::deserialize_request(vec bytes) {
  if (bytes.size() < 5) {
    throw;
  }
  vec request_slice = slice(bytes, 2, 10);
  string request_string = deserialize_string(request_slice);
  if (request_string != "Request") {
    throw;
  }
  
  vec namev = slice(bytes, 19, bytes.size()-1);
  string name = deserialize_string(namev);
 
  
  struct Request deserialized_request = {name};
  return deserialized_request;
}

#endif