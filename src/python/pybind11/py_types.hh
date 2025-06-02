
#ifndef __DEV_PY_TYPES_HH__
#define __DEV_PY_TYPES_HH__
#include <map>
#include <vector>
#include <stdint.h>
#include <cstddef>
#include <memory>
/*
This types are used to overide C++ types and communicate data with python without breaking compatibility
 with code using the std types
*/
namespace gem5{
    template<class K,class V>
    class PyMap{
        std::shared_ptr<std::map<K,V>> _map;
        public:
        PyMap(){}
        //~PyMap(){}
        PyMap(std::map<K,V>& m):_map(std::make_shared<std::map<K,V>>()){*_map=m;};
        PyMap(std::map<K,V>&& m):_map(std::make_shared<std::map<K,V>>()){*_map=m;};
        //PyMap(py::dict &d):_map(std::make_shared<std::map<K,V>>()){*_map=std::map<K,V>(d);};
        PyMap(const PyMap &dv)=delete;
        PyMap(const PyMap &&dv)=delete;
        const std::map<K,V>& const_map() const{return *_map; }
        std::map<K,V>& map() {return *_map; }
        PyMap& operator=(const PyMap& v){_map=std::shared_ptr<std::map<K,V>>(v._map);return *this;};
        //PyMap& operator=(const PyMap&& v){_map=v._map;return *this;}
        //PyMap& operator=(const std::map<K,V>& v){_map=v;return *this;}
        V& operator[](K k){return map()[k];}
        size_t size()const {return const_map().size();}
        void delitem(K k){map().erase(k);}
        V getitem(K k)const { return const_map().at(k);}
        void setitem(K k,V val){map()[k]=val;}
        std::vector<K> keys() const{
           std::vector<K> keys;
            for(auto it : const_map()){
                keys.push_back(it.first);
            }
            return keys;
        }
        std::vector<V> values() const{
           std::vector<V> values;
            for(auto it : const_map()){
                values.push_back(it.second);
            }
            return values;
        }
        auto begin() const{return const_map().begin();}
        auto end() const{return const_map().end();}
        bool contains(K k)const{
            auto f=const_map().find(k);
            return f!=const_map().end();
        }
    };

    class PyData{
        //DataPtr type (handle vector property)
        public:
        std::vector<uint8_t> d;
        public:
        PyData(){}
        PyData(const size_t& s):d(s){}
        PyData(std::vector<uint8_t>& d_i):d(d_i){}
        PyData(std::vector<uint8_t>&& d_i):d(d_i){}
        PyData(PyData &dv)=delete;
        PyData(PyData &&dv)=delete;
        PyData& operator=(const gem5::PyData& v){d=v.d;return *this;}
        size_t size(){return d.size();};
        uint8_t* data(){return d.data();};
    };

}
#endif// __DEV_PY_TYPES_HH__