package data_structures

import (
	"encoding/binary"
	"fmt"
	"io"
)

type sNode struct {
	value string
	next  *sNode
}

type Stack struct {
	top *sNode
}

func NewStack() *Stack {
	return &Stack{top: nil}
}

func (s *Stack) Push(value string) {
	s.top = &sNode{value: value, next: s.top}
}

func (s *Stack) Pop() string {
	if s.top == nil {
		return ""
	}
	val := s.top.value
	s.top = s.top.next
	return val
}

func (s *Stack) Read(w io.Writer) {
	if w == nil {
		w = io.Discard
	}
	curr := s.top
	for curr != nil {
		fmt.Fprintf(w, "%s ", curr.value)
		curr = curr.next
	}
	fmt.Fprintln(w)
}

func (s *Stack) SaveBin(w io.Writer) error {
	count := 0
	curr := s.top
	for curr != nil {
		count++
		curr = curr.next
	}
	binary.Write(w, binary.LittleEndian, int32(count))
	curr = s.top
	for curr != nil {
		binary.Write(w, binary.LittleEndian, int32(len(curr.value)))
		w.Write([]byte(curr.value))
		curr = curr.next
	}
	return nil
}

func (s *Stack) LoadBin(r io.Reader) error {
	var count int32
	binary.Read(r, binary.LittleEndian, &count)
	var temp []string
	for i := 0; i < int(count); i++ {
		var len int32
		binary.Read(r, binary.LittleEndian, &len)
		buf := make([]byte, len)
		io.ReadFull(r, buf)
		temp = append(temp, string(buf))
	}
	for i := len(temp) - 1; i >= 0; i-- {
		s.Push(temp[i])
	}
	return nil
}

func (s *Stack) SaveText(w io.Writer) error {
	count := 0
	curr := s.top
	for curr != nil {
		count++
		curr = curr.next
	}
	fmt.Fprintf(w, "%d ", count)
	curr = s.top
	for curr != nil {
		fmt.Fprintf(w, "%s ", curr.value)
		curr = curr.next
	}
	return nil
}

func (s *Stack) LoadText(r io.Reader) error {
	var count int
	fmt.Fscanf(r, "%d", &count)
	temp := make([]string, count)
	for i := 0; i < count; i++ {
		fmt.Fscanf(r, "%s", &temp[i])
	}
	for i := count - 1; i >= 0; i-- {
		s.Push(temp[i])
	}
	return nil
}
