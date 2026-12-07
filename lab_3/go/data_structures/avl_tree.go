package data_structures

import (
	"encoding/binary"
	"fmt"
	"io"
)

type tNode struct {
	value  int
	height int
	left   *tNode
	right  *tNode
}

type AvlTree struct {
	root *tNode
}

func NewAvlTree() *AvlTree {
	return &AvlTree{root: nil}
}

func height(n *tNode) int {
	if n == nil {
		return 0
	}
	return n.height
}

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func updateHeight(n *tNode) {
	n.height = 1 + max(height(n.left), height(n.right))
}

func balanceFactor(n *tNode) int {
	if n == nil {
		return 0
	}
	return height(n.left) - height(n.right)
}

func rotateRight(y *tNode) *tNode {
	x := y.left
	sub := x.right
	x.right = y
	y.left = sub
	updateHeight(y)
	updateHeight(x)
	return x
}

func rotateLeft(x *tNode) *tNode {
	y := x.right
	sub := y.left
	y.left = x
	x.right = sub
	updateHeight(x)
	updateHeight(y)
	return y
}

func balance(n *tNode) *tNode {
	if n == nil {
		return n
	}
	updateHeight(n)
	bf := balanceFactor(n)
	if bf > 1 {
		if balanceFactor(n.left) < 0 {
			n.left = rotateLeft(n.left)
		}
		return rotateRight(n)
	}
	if bf < -1 {
		if balanceFactor(n.right) > 0 {
			n.right = rotateRight(n.right)
		}
		return rotateLeft(n)
	}
	return n
}

func (t *AvlTree) insertNode(n *tNode, val int) *tNode {
	if n == nil {
		return &tNode{value: val, height: 1}
	}
	if val < n.value {
		n.left = t.insertNode(n.left, val)
	} else if val > n.value {
		n.right = t.insertNode(n.right, val)
	} else {
		return n
	}
	return balance(n)
}

func (t *AvlTree) Insert(val int) {
	t.root = t.insertNode(t.root, val)
}

func (t *AvlTree) readPreOrder(n *tNode, w io.Writer) {
	if n == nil {
		return
	}
	fmt.Fprintf(w, "%d ", n.value)
	t.readPreOrder(n.left, w)
	t.readPreOrder(n.right, w)
}

func (t *AvlTree) Read(w io.Writer) {
	if w == nil {
		w = io.Discard
	}
	t.readPreOrder(t.root, w)
	fmt.Fprintln(w)
}

func (t *AvlTree) Find(val int) bool {
	curr := t.root
	for curr != nil {
		if curr.value == val {
			return true
		}
		if val < curr.value {
			curr = curr.left
		} else {
			curr = curr.right
		}
	}
	return false
}

func (t *AvlTree) minNode(n *tNode) *tNode {
	for n.left != nil {
		n = n.left
	}
	return n
}

func (t *AvlTree) removeNode(n *tNode, val int) *tNode {
	if n == nil {
		return nil
	}
	if val < n.value {
		n.left = t.removeNode(n.left, val)
	} else if val > n.value {
		n.right = t.removeNode(n.right, val)
	} else {
		if n.left == nil || n.right == nil {
			var temp *tNode
			if n.left != nil {
				temp = n.left
			} else {
				temp = n.right
			}
			if temp == nil {
				n = nil
			} else {
				*n = *temp
			}
		} else {
			temp := t.minNode(n.right)
			n.value = temp.value
			n.right = t.removeNode(n.right, temp.value)
		}
	}
	if n == nil {
		return nil
	}
	return balance(n)
}

func (t *AvlTree) Remove(val int) {
	t.root = t.removeNode(t.root, val)
}

func (t *AvlTree) saveNodeBin(n *tNode, w io.Writer) {
	hasNode := n != nil
	binary.Write(w, binary.LittleEndian, hasNode)
	if hasNode {
		binary.Write(w, binary.LittleEndian, int32(n.value))
		t.saveNodeBin(n.left, w)
		t.saveNodeBin(n.right, w)
	}
}

func (t *AvlTree) SaveBin(w io.Writer) error {
	t.saveNodeBin(t.root, w)
	return nil
}

func (t *AvlTree) loadNodeBin(r io.Reader) *tNode {
	var hasNode bool
	binary.Read(r, binary.LittleEndian, &hasNode)
	if !hasNode {
		return nil
	}
	var val int32
	binary.Read(r, binary.LittleEndian, &val)
	n := &tNode{value: int(val)}
	n.left = t.loadNodeBin(r)
	n.right = t.loadNodeBin(r)
	updateHeight(n)
	return n
}

func (t *AvlTree) LoadBin(r io.Reader) error {
	t.root = t.loadNodeBin(r)
	return nil
}

func (t *AvlTree) saveNodeText(n *tNode, w io.Writer) {
	if n == nil {
		fmt.Fprintf(w, "# ")
		return
	}
	fmt.Fprintf(w, "%d ", n.value)
	t.saveNodeText(n.left, w)
	t.saveNodeText(n.right, w)
}

func (t *AvlTree) SaveText(w io.Writer) error {
	t.saveNodeText(t.root, w)
	return nil
}

func (t *AvlTree) loadNodeText(r io.Reader) *tNode {
	var token string
	fmt.Fscanf(r, "%s", &token)
	if token == "#" {
		return nil
	}
	var val int
	fmt.Sscanf(token, "%d", &val)
	n := &tNode{value: val}
	n.left = t.loadNodeText(r)
	n.right = t.loadNodeText(r)
	updateHeight(n)
	return n
}

func (t *AvlTree) LoadText(r io.Reader) error {
	t.root = t.loadNodeText(r)
	return nil
}
