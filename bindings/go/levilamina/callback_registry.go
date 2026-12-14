package levilamina

import (
	"sync"
	"unsafe"
)

// Callback user data crosses the C ABI as an integer-shaped opaque pointer. Unlike
// runtime/cgo.Handle, the registry lets an in-flight callback keep a local reference while
// unregister removes the token. A late host snapshot then becomes a harmless missing lookup.
var callbacks = struct {
	sync.RWMutex
	next    uintptr
	entries map[uintptr]any
}{entries: make(map[uintptr]any)}

func registerCallback(value any) uintptr {
	callbacks.Lock()
	defer callbacks.Unlock()
	if callbacks.next == ^uintptr(0) {
		panic("pier Go callback token space exhausted")
	}
	callbacks.next++
	id := callbacks.next
	callbacks.entries[id] = value
	return id
}

func forgetCallback(id uintptr) {
	if id == 0 {
		return
	}
	callbacks.Lock()
	delete(callbacks.entries, id)
	callbacks.Unlock()
}

func callbackValue(user unsafe.Pointer) (any, bool) {
	callbacks.RLock()
	value, exists := callbacks.entries[uintptr(user)]
	callbacks.RUnlock()
	return value, exists
}

// takeCallback makes one-shot callbacks idempotent. The returned value remains alive if a
// concurrent host snapshot invokes the same token after this point.
func takeCallback(user unsafe.Pointer) (any, bool) {
	id := uintptr(user)
	callbacks.Lock()
	value, exists := callbacks.entries[id]
	if exists {
		delete(callbacks.entries, id)
	}
	callbacks.Unlock()
	return value, exists
}

type scheduledCallback struct {
	mu        sync.Mutex
	token     uintptr
	id        TaskID
	done      bool
	cancelled bool
	fn        func()
}

var scheduledCallbacks = struct {
	sync.Mutex
	byID map[TaskID]*scheduledCallback
}{byID: make(map[TaskID]*scheduledCallback)}

func newScheduledCallback(fn func()) (*scheduledCallback, uintptr) {
	state := &scheduledCallback{fn: fn}
	state.token = registerCallback(state)
	return state, state.token
}

func trackScheduledCallback(id TaskID, state *scheduledCallback) {
	state.mu.Lock()
	if !state.done && !state.cancelled {
		state.id = id
		scheduledCallbacks.Lock()
		scheduledCallbacks.byID[id] = state
		scheduledCallbacks.Unlock()
	}
	state.mu.Unlock()
}

func (state *scheduledCallback) run() {
	state.mu.Lock()
	if state.done || state.cancelled {
		state.mu.Unlock()
		return
	}
	state.done = true
	id, fn := state.id, state.fn
	state.fn = nil
	state.mu.Unlock()
	forgetScheduledCallback(id, state)
	if fn != nil {
		fn()
	}
}

func (state *scheduledCallback) cancel() {
	state.mu.Lock()
	if state.done {
		state.mu.Unlock()
		return
	}
	state.cancelled = true
	state.fn = nil
	id, token := state.id, state.token
	state.mu.Unlock()
	forgetScheduledCallback(id, state)
	forgetCallback(token)
}

func forgetScheduledCallback(id TaskID, state *scheduledCallback) {
	if id == 0 {
		return
	}
	scheduledCallbacks.Lock()
	if scheduledCallbacks.byID[id] == state {
		delete(scheduledCallbacks.byID, id)
	}
	scheduledCallbacks.Unlock()
}

func cancelScheduledCallback(id TaskID) {
	scheduledCallbacks.Lock()
	state := scheduledCallbacks.byID[id]
	delete(scheduledCallbacks.byID, id)
	scheduledCallbacks.Unlock()
	if state != nil {
		state.cancel()
	}
}

// retireCallbacks releases closures at mod unload while making late host snapshots no-ops.
// A callback that already looked up its value keeps it alive on its own stack.
func retireCallbacks() {
	callbacks.Lock()
	clear(callbacks.entries)
	callbacks.Unlock()

	scheduledCallbacks.Lock()
	pending := make([]*scheduledCallback, 0, len(scheduledCallbacks.byID))
	for _, state := range scheduledCallbacks.byID {
		pending = append(pending, state)
	}
	clear(scheduledCallbacks.byID)
	scheduledCallbacks.Unlock()
	for _, state := range pending {
		state.cancel()
	}
}
