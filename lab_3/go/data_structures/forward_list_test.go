package data_structures

import (
	"bytes"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestForwardList(t *testing.T) {
	l := NewForwardList()

	assert.Equal(t, "", l.PopFront())
	assert.Equal(t, "", l.PopBack())
	assert.Equal(t, "", l.RemoveBefore("A"))
	assert.Equal(t, "", l.RemoveAfter("A"))
	assert.Equal(t, "", l.Remove("A"))

	l.InsertBefore("A", "B")
	l.InsertAfter("A", "B")

	l.PushBack("B")
	l.PushBack("C")
	l.PushBack("D")

	l.InsertBefore("B", "A")
	l.InsertBefore("D", "C.5")
	l.InsertBefore("99", "Ghost")

	assert.True(t, l.Find("A"))
	assert.True(t, l.Find("C"))
	assert.False(t, l.Find("99"))

	l.InsertAfter("D", "E")
	l.InsertAfter("99", "Ghost")

	assert.Equal(t, "E", l.PopBack())

	assert.Equal(t, "C", l.RemoveBefore("C.5"))
	assert.Equal(t, "", l.RemoveBefore("A"))

	assert.Equal(t, "C.5", l.RemoveAfter("B"))
	assert.Equal(t, "", l.RemoveAfter("D"))

	assert.Equal(t, "B", l.Remove("B"))
	assert.Equal(t, "", l.Remove("99"))

	assert.Equal(t, "A", l.PopFront())

	l.PushBack("X")
	l.PushBack("Y")
	assert.Equal(t, "X", l.Remove("X"))
	assert.Equal(t, "Y", l.PopBack())

	l.PushBack("1")
	l.PushBack("2")

	var buf bytes.Buffer
	l.Read(&buf)
	assert.Equal(t, "D 1 2 \n", buf.String())

	buf.Reset()
	l.SaveBin(&buf)
	l2 := NewForwardList()
	l2.LoadBin(&buf)
	assert.True(t, l2.Find("1"))
	assert.True(t, l2.Find("2"))

	buf.Reset()
	l.SaveText(&buf)
	l3 := NewForwardList()
	l3.LoadText(&buf)
	buf.Reset()
	l3.Read(&buf)
	assert.Equal(t, "D 1 2 \n", buf.String())
}
