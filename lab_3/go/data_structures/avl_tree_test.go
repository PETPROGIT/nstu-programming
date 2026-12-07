package data_structures

import (
	"bytes"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestAvlTreeRotations(t *testing.T) {
	t1 := NewAvlTree()
	t1.Insert(30)
	t1.Insert(20)
	t1.Insert(10)
	assert.True(t, t1.Find(10))

	t2 := NewAvlTree()
	t2.Insert(10)
	t2.Insert(30)
	t2.Insert(20)
	assert.True(t, t2.Find(30))

	t3 := NewAvlTree()
	t3.Insert(30)
	t3.Insert(10)
	t3.Insert(20)
	assert.True(t, t3.Find(20))

	t4 := NewAvlTree()
	t4.Insert(10)
	t4.Insert(20)
	t4.Insert(30)
	assert.True(t, t4.Find(30))

	t4.Remove(99)
	t4.Remove(20)
	assert.False(t, t4.Find(20))
}

func TestAvlTreeSerialization(t *testing.T) {
	tree := NewAvlTree()
	tree.Insert(10)
	tree.Insert(5)
	tree.Insert(15)
	tree.Insert(3)
	tree.Insert(7)

	var buf bytes.Buffer
	tree.SaveBin(&buf)
	tree2 := NewAvlTree()
	tree2.LoadBin(&buf)
	assert.True(t, tree2.Find(3))
	assert.True(t, tree2.Find(15))

	buf.Reset()
	tree.SaveText(&buf)
	tree3 := NewAvlTree()
	tree3.LoadText(&buf)
	assert.True(t, tree3.Find(7))
	assert.True(t, tree3.Find(10))
}
