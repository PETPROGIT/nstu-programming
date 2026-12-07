package data_structures

import (
	"bytes"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestQueue(t *testing.T) {
	q := NewQueue()
	assert.Equal(t, "", q.Pop())

	q.Push("A")
	q.Push("B")
	assert.Equal(t, "A", q.Pop())
	assert.Equal(t, "B", q.Pop())
	assert.Equal(t, "", q.Pop())

	q.Push("C")
	q.Push("D")
	var buf bytes.Buffer
	q.SaveBin(&buf)
	q2 := NewQueue()
	q2.LoadBin(&buf)
	assert.Equal(t, "C", q2.Pop())
	assert.Equal(t, "D", q2.Pop())

	buf.Reset()
	q.SaveText(&buf)
	q3 := NewQueue()
	q3.LoadText(&buf)
	buf.Reset()
	q3.Read(&buf)
	assert.Equal(t, "C D \n", buf.String())
}
