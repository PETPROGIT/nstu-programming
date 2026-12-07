package data_structures

import (
	"bytes"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestStack(t *testing.T) {
	s := NewStack()
	assert.Equal(t, "", s.Pop())

	s.Push("Bottom")
	s.Push("Top")
	assert.Equal(t, "Top", s.Pop())
	assert.Equal(t, "Bottom", s.Pop())

	s.Push("X")
	s.Push("Y")
	var buf bytes.Buffer
	s.SaveBin(&buf)
	s2 := NewStack()
	s2.LoadBin(&buf)
	assert.Equal(t, "Y", s2.Pop())
	assert.Equal(t, "X", s2.Pop())

	buf.Reset()
	s.SaveText(&buf)
	s3 := NewStack()
	s3.LoadText(&buf)
	buf.Reset()
	s3.Read(&buf)
	assert.Equal(t, "Y X \n", buf.String())
}
