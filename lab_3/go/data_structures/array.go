package data_structures

import (
	"encoding/binary"
	"fmt"
	"io"
)

type Array struct {
	data     []string
	size     int
	capacity int
}

func NewArray() *Array {
	return &Array{
		data:     make([]string, 1),
		size:     0,
		capacity: 1,
	}
}

func (a *Array) resize(newCap int) {
	newData := make([]string, newCap)
	copy(newData, a.data)
	a.data = newData
	a.capacity = newCap
}

func (a *Array) PushBack(value string) {
	if a.size == a.capacity {
		a.resize(a.capacity * 2)
	}
	a.data[a.size] = value
	a.size++
}

func (a *Array) Get(index int) string {
	if index < 0 || index >= a.size {
		panic("out of bounds")
	}
	return a.data[index]
}

func (a *Array) Length() int {
	return a.size
}

func (a *Array) Read(w io.Writer) {
	if w == nil {
		w = io.Discard
	}
	for i := 0; i < a.size; i++ {
		fmt.Fprintf(w, "%s ", a.data[i])
	}
	fmt.Fprintln(w)
}

func (a *Array) SaveBin(w io.Writer) error {
	binary.Write(w, binary.LittleEndian, int32(a.size))
	for i := 0; i < a.size; i++ {
		str := a.data[i]
		binary.Write(w, binary.LittleEndian, int32(len(str)))
		w.Write([]byte(str))
	}
	return nil
}

func (a *Array) LoadBin(r io.Reader) error {
	var newSize int32
	binary.Read(r, binary.LittleEndian, &newSize)
	for i := 0; i < int(newSize); i++ {
		var len int32
		binary.Read(r, binary.LittleEndian, &len)
		buf := make([]byte, len)
		io.ReadFull(r, buf)
		a.PushBack(string(buf))
	}
	return nil
}

func (a *Array) SaveText(w io.Writer) error {
	fmt.Fprintf(w, "%d ", a.size)
	for i := 0; i < a.size; i++ {
		fmt.Fprintf(w, "%s ", a.data[i])
	}
	return nil
}

func (a *Array) LoadText(r io.Reader) error {
	var newSize int
	fmt.Fscanf(r, "%d", &newSize)
	for i := 0; i < newSize; i++ {
		var str string
		fmt.Fscanf(r, "%s", &str)
		a.PushBack(str)
	}
	return nil
}
