package data_structures

import (
	"encoding/binary"
	"fmt"
	"io"
)

type Method int

const (
	LINEAR Method = iota
	DOUBLE
)

type entry struct {
	key        string
	value      string
	isOccupied bool
	isDeleted  bool
}

type HashTable struct {
	data     []entry
	size     int
	capacity int
	method   Method
}

func NewHashTable(cap int, m Method) *HashTable {
	if cap == 0 {
		cap = 16
	}
	return &HashTable{
		data:     make([]entry, cap),
		size:     0,
		capacity: cap,
		method:   m,
	}
}

func (h *HashTable) foldingHash(key string) int {
	sumAscii := 0
	for _, c := range []byte(key) {
		sumAscii += int(c)
	}
	sum := 0
	k := sumAscii
	for k > 0 {
		sum += k % 1000
		k /= 1000
	}
	return sum
}

func (h *HashTable) resize() {
	oldData := h.data
	h.capacity *= 2
	h.data = make([]entry, h.capacity)
	h.size = 0
	for i := 0; i < len(oldData); i++ {
		if oldData[i].isOccupied && !oldData[i].isDeleted {
			h.Insert(oldData[i].key, oldData[i].value)
		}
	}
}

func (h *HashTable) Insert(key, value string) {
	if h.size*10 >= h.capacity*7 {
		h.resize()
	}
	baseHash := h.foldingHash(key)
	index := baseHash % h.capacity
	step := 1
	if h.method == DOUBLE {
		step = 7 - (baseHash % 7)
	}
	firstDeleted := -1
	for i := 0; i < h.capacity; i++ {
		if !h.data[index].isOccupied {
			if firstDeleted != -1 {
				index = firstDeleted
			}
			h.data[index].key = key
			h.data[index].value = value
			h.data[index].isOccupied = true
			h.data[index].isDeleted = false
			h.size++
			return
		} else if h.data[index].isDeleted {
			if firstDeleted == -1 {
				firstDeleted = index
			}
		} else if h.data[index].key == key {
			h.data[index].value = value
			return
		}
		index = (index + step) % h.capacity
	}
}

func (h *HashTable) Find(key string) (string, bool) {
	baseHash := h.foldingHash(key)
	index := baseHash % h.capacity
	step := 1
	if h.method == DOUBLE {
		step = 7 - (baseHash % 7)
	}
	for i := 0; i < h.capacity; i++ {
		if !h.data[index].isOccupied {
			return "", false
		}
		if !h.data[index].isDeleted && h.data[index].key == key {
			return h.data[index].value, true
		}
		index = (index + step) % h.capacity
	}
	return "", false
}

func (h *HashTable) Remove(key string) string {
	baseHash := h.foldingHash(key)
	index := baseHash % h.capacity
	step := 1
	if h.method == DOUBLE {
		step = 7 - (baseHash % 7)
	}
	for i := 0; i < h.capacity; i++ {
		if !h.data[index].isOccupied {
			return ""
		}
		if !h.data[index].isDeleted && h.data[index].key == key {
			h.data[index].isDeleted = true
			h.size--
			return h.data[index].value
		}
		index = (index + step) % h.capacity
	}
	return ""
}

func (h *HashTable) SaveBin(w io.Writer) error {
	binary.Write(w, binary.LittleEndian, int32(h.capacity))
	binary.Write(w, binary.LittleEndian, int32(h.size))
	binary.Write(w, binary.LittleEndian, int32(h.method))
	for i := 0; i < h.capacity; i++ {
		if h.data[i].isOccupied && !h.data[i].isDeleted {
			binary.Write(w, binary.LittleEndian, int32(len(h.data[i].key)))
			w.Write([]byte(h.data[i].key))
			binary.Write(w, binary.LittleEndian, int32(len(h.data[i].value)))
			w.Write([]byte(h.data[i].value))
		}
	}
	return nil
}

func (h *HashTable) LoadBin(r io.Reader) error {
	var cap, size, m int32
	binary.Read(r, binary.LittleEndian, &cap)
	binary.Read(r, binary.LittleEndian, &size)
	binary.Read(r, binary.LittleEndian, &m)
	h.capacity = int(cap)
	h.size = 0
	h.method = Method(m)
	h.data = make([]entry, h.capacity)
	for i := 0; i < int(size); i++ {
		var kLen, vLen int32
		binary.Read(r, binary.LittleEndian, &kLen)
		kBuf := make([]byte, kLen)
		io.ReadFull(r, kBuf)
		binary.Read(r, binary.LittleEndian, &vLen)
		vBuf := make([]byte, vLen)
		io.ReadFull(r, vBuf)
		h.Insert(string(kBuf), string(vBuf))
	}
	return nil
}

func (h *HashTable) SaveText(w io.Writer) error {
	fmt.Fprintf(w, "%d %d %d ", h.capacity, int(h.method), h.size)
	for i := 0; i < h.capacity; i++ {
		if h.data[i].isOccupied && !h.data[i].isDeleted {
			fmt.Fprintf(w, "%s %s ", h.data[i].key, h.data[i].value)
		}
	}
	return nil
}

func (h *HashTable) LoadText(r io.Reader) error {
	var cap, m, size int
	fmt.Fscanf(r, "%d %d %d", &cap, &m, &size)
	h.capacity = cap
	h.size = 0
	h.method = Method(m)
	h.data = make([]entry, h.capacity)
	for i := 0; i < size; i++ {
		var k, v string
		fmt.Fscanf(r, "%s %s", &k, &v)
		h.Insert(k, v)
	}
	return nil
}
