package data_structures

import (
	"bytes"
	"github.com/stretchr/testify/assert"
	"testing"
)

func TestArray(t *testing.T) {
	arr := NewArray()
	assert.Equal(t, 0, arr.Length())
	arr.PushBack("A")
	arr.PushBack("B")
	assert.Equal(t, 2, arr.Length())
	assert.Equal(t, "A", arr.Get(0))

	var buf bytes.Buffer
	arr.SaveBin(&buf)
	arr2 := NewArray()
	arr2.LoadBin(&buf)
	assert.Equal(t, "B", arr2.Get(1))

	buf.Reset()
	arr.SaveText(&buf)
	arr3 := NewArray()
	arr3.LoadText(&buf)
	assert.Equal(t, 2, arr3.Length())

	buf.Reset()
	arr.Read(&buf)
	assert.Equal(t, "A B \n", buf.String())
}
