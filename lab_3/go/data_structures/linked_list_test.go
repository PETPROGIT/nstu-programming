package data_structures

import (
	"bytes"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestLinkedList(t *testing.T) {
	l := NewLinkedList()

	assert.Equal(t, "", l.PopFront())
	assert.Equal(t, "", l.PopBack())
	assert.Equal(t, "", l.RemoveBefore("A"))
	assert.Equal(t, "", l.RemoveAfter("A"))
	assert.Equal(t, "", l.Remove("A"))

	l.InsertBefore("A", "B")
	l.InsertAfter("A", "B")

	l.PushBack("2")
	l.PushFront("1")
	l.PushBack("3")
	assert.True(t, l.Find("2"))
	assert.False(t, l.Find("99"))

	l.InsertBefore("2", "1.5")
	l.InsertAfter("2", "2.5")

	l.InsertBefore("99", "X")
	l.InsertAfter("99", "Y")

	assert.Equal(t, "1.5", l.RemoveBefore("2"))
	assert.Equal(t, "2.5", l.RemoveAfter("2"))
	assert.Equal(t, "1", l.Remove("1"))
	assert.Equal(t, "2", l.PopFront())
	assert.Equal(t, "3", l.PopBack())

	l.PushBack("A")
	l.PushBack("B")
	l.PushBack("C")
	assert.Equal(t, "B", l.Remove("B"))

	var buf bytes.Buffer
	l.Read(&buf)
	l.ReadReverse(&buf)
	assert.Equal(t, "A C \nC A \n", buf.String())

	buf.Reset()
	l.SaveBin(&buf)
	l2 := NewLinkedList()
	l2.LoadBin(&buf)
	assert.True(t, l2.Find("A"))
	assert.True(t, l2.Find("C"))

	buf.Reset()
	l.SaveText(&buf)
	l3 := NewLinkedList()
	l3.LoadText(&buf)
	buf.Reset()
	l3.Read(&buf)
	assert.Equal(t, "A C \n", buf.String())
}
