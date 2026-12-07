package data_structures

import (
	"encoding/binary"
	"fmt"
	"io"
)

type qNode struct {
	value string
	next  *qNode
}

type Queue struct {
	head *qNode
	tail *qNode
}

func NewQueue() *Queue {
	return &Queue{head: nil, tail: nil}
}

func (q *Queue) Push(value string) {
	newNode := &qNode{value: value}
	if q.tail == nil {
		q.head = newNode
		q.tail = newNode
	} else {
		q.tail.next = newNode
		q.tail = newNode
	}
}

func (q *Queue) Pop() string {
	if q.head == nil {
		return ""
	}
	val := q.head.value
	q.head = q.head.next
	if q.head == nil {
		q.tail = nil
	}
	return val
}

func (q *Queue) Read(w io.Writer) {
	if w == nil {
		w = io.Discard
	}
	curr := q.head
	for curr != nil {
		fmt.Fprintf(w, "%s ", curr.value)
		curr = curr.next
	}
	fmt.Fprintln(w)
}

func (q *Queue) SaveBin(w io.Writer) error {
	count := 0
	curr := q.head
	for curr != nil {
		count++
		curr = curr.next
	}
	binary.Write(w, binary.LittleEndian, int32(count))
	curr = q.head
	for curr != nil {
		binary.Write(w, binary.LittleEndian, int32(len(curr.value)))
		w.Write([]byte(curr.value))
		curr = curr.next
	}
	return nil
}

func (q *Queue) LoadBin(r io.Reader) error {
	var count int32
	binary.Read(r, binary.LittleEndian, &count)
	for i := 0; i < int(count); i++ {
		var len int32
		binary.Read(r, binary.LittleEndian, &len)
		buf := make([]byte, len)
		io.ReadFull(r, buf)
		q.Push(string(buf))
	}
	return nil
}

func (q *Queue) SaveText(w io.Writer) error {
	count := 0
	curr := q.head
	for curr != nil {
		count++
		curr = curr.next
	}
	fmt.Fprintf(w, "%d ", count)
	curr = q.head
	for curr != nil {
		fmt.Fprintf(w, "%s ", curr.value)
		curr = curr.next
	}
	return nil
}

func (q *Queue) LoadText(r io.Reader) error {
	var count int
	fmt.Fscanf(r, "%d", &count)
	for i := 0; i < count; i++ {
		var str string
		fmt.Fscanf(r, "%s", &str)
		q.Push(str)
	}
	return nil
}
