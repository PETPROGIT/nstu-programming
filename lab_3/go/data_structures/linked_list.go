package data_structures

import (
	"encoding/binary"
	"fmt"
	"io"
)

type lNode struct {
	value string
	next  *lNode
	prev  *lNode
}

type LinkedList struct {
	head *lNode
	tail *lNode
}

func NewLinkedList() *LinkedList {
	return &LinkedList{head: nil, tail: nil}
}

func (l *LinkedList) PushFront(value string) {
	newNode := &lNode{value: value, next: l.head}
	if l.head != nil {
		l.head.prev = newNode
	} else {
		l.tail = newNode
	}
	l.head = newNode
}

func (l *LinkedList) PushBack(value string) {
	newNode := &lNode{value: value, prev: l.tail}
	if l.tail != nil {
		l.tail.next = newNode
	} else {
		l.head = newNode
	}
	l.tail = newNode
}

func (l *LinkedList) InsertBefore(beforeValue, value string) {
	curr := l.head
	for curr != nil {
		if curr.value == beforeValue {
			if curr == l.head {
				l.PushFront(value)
			} else {
				newNode := &lNode{value: value, next: curr, prev: curr.prev}
				curr.prev.next = newNode
				curr.prev = newNode
			}
			return
		}
		curr = curr.next
	}
}

func (l *LinkedList) InsertAfter(afterValue, value string) {
	curr := l.head
	for curr != nil {
		if curr.value == afterValue {
			if curr == l.tail {
				l.PushBack(value)
			} else {
				newNode := &lNode{value: value, next: curr.next, prev: curr}
				curr.next.prev = newNode
				curr.next = newNode
			}
			return
		}
		curr = curr.next
	}
}

func (l *LinkedList) PopFront() string {
	if l.head == nil {
		return ""
	}
	val := l.head.value
	l.head = l.head.next
	if l.head != nil {
		l.head.prev = nil
	} else {
		l.tail = nil
	}
	return val
}

func (l *LinkedList) PopBack() string {
	if l.tail == nil {
		return ""
	}
	val := l.tail.value
	l.tail = l.tail.prev
	if l.tail != nil {
		l.tail.next = nil
	} else {
		l.head = nil
	}
	return val
}

func (l *LinkedList) RemoveBefore(beforeValue string) string {
	curr := l.head
	for curr != nil {
		if curr.value == beforeValue {
			if curr.prev == nil {
				return ""
			}
			toDelete := curr.prev
			val := toDelete.value
			if toDelete == l.head {
				l.head = curr
				curr.prev = nil
			} else {
				toDelete.prev.next = curr
				curr.prev = toDelete.prev
			}
			return val
		}
		curr = curr.next
	}
	return ""
}

func (l *LinkedList) RemoveAfter(afterValue string) string {
	curr := l.head
	for curr != nil {
		if curr.value == afterValue {
			if curr.next == nil {
				return ""
			}
			toDelete := curr.next
			val := toDelete.value
			if toDelete == l.tail {
				l.tail = curr
				curr.next = nil
			} else {
				curr.next = toDelete.next
				toDelete.next.prev = curr
			}
			return val
		}
		curr = curr.next
	}
	return ""
}

func (l *LinkedList) Remove(value string) string {
	curr := l.head
	for curr != nil {
		if curr.value == value {
			val := curr.value
			if curr == l.head {
				return l.PopFront()
			}
			if curr == l.tail {
				return l.PopBack()
			}
			curr.prev.next = curr.next
			curr.next.prev = curr.prev
			return val
		}
		curr = curr.next
	}
	return ""
}

func (l *LinkedList) Find(value string) bool {
	curr := l.head
	for curr != nil {
		if curr.value == value {
			return true
		}
		curr = curr.next
	}
	return false
}

func (l *LinkedList) Read(w io.Writer) {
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

func (l *LinkedList) ReadReverse(w io.Writer) {
	if w == nil {
		w = io.Discard
	}
	curr := l.tail
	for curr != nil {
		fmt.Fprintf(w, "%s ", curr.value)
		curr = curr.prev
	}
	fmt.Fprintln(w)
}

func (l *LinkedList) SaveBin(w io.Writer) error {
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

func (l *LinkedList) LoadBin(r io.Reader) error {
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

func (l *LinkedList) SaveText(w io.Writer) error {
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

func (l *LinkedList) LoadText(r io.Reader) error {
	var count int
	fmt.Fscanf(r, "%d", &count)
	for i := 0; i < count; i++ {
		var str string
		fmt.Fscanf(r, "%s", &str)
		l.PushBack(str)
	}
	return nil
}
