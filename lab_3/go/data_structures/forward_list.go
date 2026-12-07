package data_structures

import (
	"encoding/binary"
	"fmt"
	"io"
)

type fNode struct {
	value string
	next  *fNode
}

type ForwardList struct {
	head *fNode
}

func NewForwardList() *ForwardList {
	return &ForwardList{head: nil}
}

func (l *ForwardList) PushFront(value string) {
	l.head = &fNode{value: value, next: l.head}
}

func (l *ForwardList) PushBack(value string) {
	newNode := &fNode{value: value}
	if l.head == nil {
		l.head = newNode
		return
	}
	curr := l.head
	for curr.next != nil {
		curr = curr.next
	}
	curr.next = newNode
}

func (l *ForwardList) InsertBefore(beforeValue, value string) {
	if l.head == nil {
		return
	}
	if l.head.value == beforeValue {
		l.PushFront(value)
		return
	}
	curr := l.head
	for curr.next != nil {
		if curr.next.value == beforeValue {
			curr.next = &fNode{value: value, next: curr.next}
			return
		}
		curr = curr.next
	}
}

func (l *ForwardList) InsertAfter(afterValue, value string) {
	curr := l.head
	for curr != nil {
		if curr.value == afterValue {
			curr.next = &fNode{value: value, next: curr.next}
			return
		}
		curr = curr.next
	}
}

func (l *ForwardList) PopFront() string {
	if l.head == nil {
		return ""
	}
	val := l.head.value
	l.head = l.head.next
	return val
}

func (l *ForwardList) PopBack() string {
	if l.head == nil {
		return ""
	}
	if l.head.next == nil {
		val := l.head.value
		l.head = nil
		return val
	}
	curr := l.head
	for curr.next.next != nil {
		curr = curr.next
	}
	val := curr.next.value
	curr.next = nil
	return val
}

func (l *ForwardList) RemoveBefore(beforeValue string) string {
	if l.head == nil || l.head.next == nil {
		return ""
	}
	if l.head.next.value == beforeValue {
		return l.PopFront()
	}
	curr := l.head
	for curr.next != nil && curr.next.next != nil {
		if curr.next.next.value == beforeValue {
			val := curr.next.value
			curr.next = curr.next.next
			return val
		}
		curr = curr.next
	}
	return ""
}

func (l *ForwardList) RemoveAfter(afterValue string) string {
	curr := l.head
	for curr != nil {
		if curr.value == afterValue {
			if curr.next != nil {
				val := curr.next.value
				curr.next = curr.next.next
				return val
			}
			return ""
		}
		curr = curr.next
	}
	return ""
}

func (l *ForwardList) Remove(value string) string {
	if l.head == nil {
		return ""
	}
	if l.head.value == value {
		return l.PopFront()
	}
	curr := l.head
	for curr.next != nil {
		if curr.next.value == value {
			val := curr.next.value
			curr.next = curr.next.next
			return val
		}
		curr = curr.next
	}
	return ""
}

func (l *ForwardList) Find(value string) bool {
	curr := l.head
	for curr != nil {
		if curr.value == value {
			return true
		}
		curr = curr.next
	}
	return false
}

func (l *ForwardList) Read(w io.Writer) {
	if w == nil {
		w = io.Discard
	}
	curr := l.head
	for curr != nil {
		fmt.Fprintf(w, "%s ", curr.value)
		curr = curr.next
	}
	fmt.Fprintln(w)
}

func (l *ForwardList) SaveBin(w io.Writer) error {
	count := 0
	curr := l.head
	for curr != nil {
		count++
		curr = curr.next
	}
	binary.Write(w, binary.LittleEndian, int32(count))
	curr = l.head
	for curr != nil {
		binary.Write(w, binary.LittleEndian, int32(len(curr.value)))
		w.Write([]byte(curr.value))
		curr = curr.next
	}
	return nil
}

func (l *ForwardList) LoadBin(r io.Reader) error {
	var count int32
	binary.Read(r, binary.LittleEndian, &count)
	for i := 0; i < int(count); i++ {
		var len int32
		binary.Read(r, binary.LittleEndian, &len)
		buf := make([]byte, len)
		io.ReadFull(r, buf)
		l.PushBack(string(buf))
	}
	return nil
}

func (l *ForwardList) SaveText(w io.Writer) error {
	count := 0
	curr := l.head
	for curr != nil {
		count++
		curr = curr.next
	}
	fmt.Fprintf(w, "%d ", count)
	curr = l.head
	for curr != nil {
		fmt.Fprintf(w, "%s ", curr.value)
		curr = curr.next
	}
	return nil
}

func (l *ForwardList) LoadText(r io.Reader) error {
	var count int
	fmt.Fscanf(r, "%d", &count)
	for i := 0; i < count; i++ {
		var str string
		fmt.Fscanf(r, "%s", &str)
		l.PushBack(str)
	}
	return nil
}
