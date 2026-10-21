.syntax unified
.cpu arm7tdmi
.thumb
blob_file:
.word 0x45444642, 0x31475542
.word 1, blob_end - blob_file
.word init_hook, input_hook, render, update, modal_vtable, config, start_modal
.word noop,0,0,0,0
blob_start:
config:
.space 64
modal_vtable:
.space 24

.macro CALL target
 push {r3}
 ldr r3, =\target
 mov ip,r3
 pop {r3}
 bl trampoline
.endm
trampoline:
 bx ip
noop:
 bx lr

// Extend the retail Options screen without replacing its existing entries.
init_hook:
 push {r4,r5,r6,lr}
 sub sp, #32
 movs r4,r0
 CALL 0x080147b9
 movs r0,#3
 str r0,[sp]
 movs r0,#0
 mvns r0,r0
 str r0,[sp,#4]
 str r0,[sp,#8]
 str r0,[sp,#24]
 ldr r0,=debug_label
 str r0,[sp,#12]
 movs r0,#120
 str r0,[sp,#16]
 movs r0,#94
 str r0,[sp,#20]
 movs r0,#1
 str r0,[sp,#28]
 movs r0,#0
 movs r1,r4
 movs r2,#5
 movs r3,#2
 ldr r5,=0x080060f9
 bl call_r5
 movs r1,r0
 movs r0,r4
 CALL 0x0800664f
 add sp,#32
 pop {r4,r5,r6,pc}
call_r5:
 bx r5
.ltorg

input_hook:
 cmp r2,#0
 bne original_input
 movs r3,r0
 adds r3,#255
 adds r3,#1
 ldr r3,[r3,#12]
 cmp r3,#5
 bne original_input
 b start_modal
original_input:
 ldr r3,=0x08014ac9
 bx r3
.ltorg

// Modal state is owned by this stack frame, so no fixed RAM is reserved.
start_modal:
 push {r4,r5,r6,r7,lr}
 sub sp,#68
 movs r7,r0
 mov r4,sp
 movs r0,#0
 movs r1,#0
zero_state:
 str r0,[r4,r1]
 adds r1,#4
 cmp r1,#64
 blo zero_state
 ldr r0,=modal_vtable
 str r0,[r4]
 movs r0,#1
 str r0,[r4,#40]
 movs r0,#2
 str r0,[r4,#28]
 ldr r0,=config
 ldr r1,[r0,#24]
 ldr r1,[r1]
 cmp r1,#0
 beq no_player
 ldr r2,[r1,#0x7c]
 // World coordinates use 24.8 fixed point at actor + 0x1a0.
 movs r2,#0xd0
 lsls r2,r2,#1
 adds r1,r1,r2
 ldr r2,[r1]
 asrs r2,r2,#8
 str r2,[r4,#20]
 ldr r2,[r1,#4]
 asrs r2,r2,#8
 str r2,[r4,#24]
no_player:
 ldr r1,[r0,#28]
 ldr r1,[r1,#12]
 cmp r1,#0
 beq initial_ready
 ldrh r5,[r1]
 ldr r1,[r0,#8]
 ldr r2,[r0,#12]
 movs r6,#0
find_current:
 ldrh r3,[r1,#4]
 cmp r3,r5
 beq found_current
 adds r1,#16
 adds r6,#1
 cmp r6,r2
 blo find_current
 b initial_ready
found_current:
 str r6,[r4,#12]
 ldr r0,[r1,#8]
 movs r1,#0
 ldrsh r2,[r0,r1]
 str r2,[r4,#20]
 movs r1,#2
 ldrsh r2,[r0,r1]
 str r2,[r4,#24]
initial_ready:
 movs r0,r4
 CALL 0x0803d8a1
 ldr r0,[r4,#36]
 cmp r0,#0
 beq cancelled
 movs r0,r4
 bl queue_action
 cmp r0,#0
 beq cancelled
 movs r0,#1
 CALL 0x0803d877
 b done_modal
cancelled:
 movs r0,r7
 CALL 0x08014771
 // Force the original Options page to repaint after our overlay closes.
 movs r1,r7
 adds r1,#255
 adds r1,#1
 movs r0,#0
 str r0,[r1,#16]
done_modal:
 movs r0,#1
 add sp,#68
 pop {r4,r5,r6,r7,pc}
.ltorg

// Native canvas, native menu background, native font. No emulator overlays.
render:
 ldr r1,[r0,#40]
 cmp r1,#0
 bne render_dirty
 bx lr
render_dirty:
 movs r1,#0
 str r1,[r0,#40]
 push {r4,r5,r6,r7,lr}
 sub sp,#88
 movs r7,r0
 add r4,sp,#32
 movs r0,r4
 movs r1,#240
 movs r2,#160
 CALL 0x0803f541
 ldr r3,[r4,#40]
 ldr r0,[r4,#44]
 str r0,[sp]
 movs r0,r4
 movs r1,#0
 movs r2,#0
 CALL 0x08004f1d
 movs r0,#8
 str r0,[sp,#4]
 movs r0,#24
 str r0,[sp,#8]
 movs r0,#232
 str r0,[sp,#12]
 movs r0,#152
 str r0,[sp,#16]
 movs r0,r4
 add r1,sp,#4
 CALL 0x08004f51
 ldr r0,=0x086b8034
 ldr r0,[r0,#8]
 str r0,[r4,#12]
 ldr r0,=0x0803f5a5
 str r0,[r4,#32]
 movs r0,#1
 strb r0,[r4]
 strb r0,[r4,#2]
 movs r0,#5
 strb r0,[r4,#3]
 movs r0,#120
 str r0,[r4,#4]
 movs r0,#16
 str r0,[r4,#8]
 movs r0,r4
 ldr r1,=debug_label
 CALL 0x0803dadb
 movs r5,#0
row_loop:
 movs r0,#0
 strb r0,[r4]
 movs r0,#20
 str r0,[r4,#4]
 movs r0,#14
 muls r0,r5
 adds r0,#34
 cmp r5,#6
 bne normal_row_y
 adds r0,#4
normal_row_y:
 str r0,[r4,#8]
 movs r0,#2
 ldr r1,[r7,#4]
 cmp r1,r5
 bne not_selected
 movs r0,#6
not_selected:
 strb r0,[r4,#3]
 cmp r5,#0
 bne row_map
 ldr r0,=config
 ldr r0,[r0]
 ldr r1,[r7,#8]
 lsls r1,r1,#3
 ldr r1,[r0,r1]
 b draw_row
row_map:
 cmp r5,#1
 bne row_state
 ldr r0,=config
 ldr r0,[r0,#8]
 ldr r1,[r7,#12]
 lsls r1,r1,#4
 ldr r1,[r0,r1]
 b draw_row
row_state:
 cmp r5,#2
 bne row_x
 ldr r2,[r7,#16]
 ldr r1,=state_format
 b format_row
row_x:
 cmp r5,#3
 bne row_y
 ldr r2,[r7,#20]
 ldr r1,=x_format
 b format_row
row_y:
 cmp r5,#4
 bne row_facing
 ldr r2,[r7,#24]
 ldr r1,=y_format
 b format_row
row_facing:
 cmp r5,#5
 bne row_action
 ldr r0,=directions
 ldr r1,[r7,#32]
 lsls r1,r1,#2
 ldr r1,[r0,r1]
 b draw_row
row_action:
 ldr r0,=actions
 ldr r1,[r7,#28]
 lsls r1,r1,#2
 ldr r1,[r0,r1]
 b draw_row
format_row:
 movs r0,r4
 CALL 0x0803dc97
 b next_row
draw_row:
 movs r0,r4
 CALL 0x0803dadb
next_row:
 adds r5,#1
 cmp r5,#7
 blo row_loop
 movs r0,#2
 strb r0,[r4,#3]
 movs r0,#144
 str r0,[r4,#8]
 movs r0,r4
 ldr r1,=help_label
 CALL 0x0803dadb
 movs r0,r4
 ldr r1,=0x06000040
 CALL 0x08049151
 movs r0,r4
 movs r1,#0
 CALL 0x0803f58d
 add sp,#88
 pop {r4,r5,r6,r7,pc}
.ltorg

update:
 push {r4,r5,r6,lr}
 movs r4,r0
 ldr r0,=0x086b8034
 ldr r0,[r0]
 ldrh r5,[r0,#4]
 movs r0,#2
 tst r5,r0
 beq not_back
 movs r0,#1
 pop {r4,r5,r6,pc}
not_back:
 movs r0,#1
 tst r5,r0
 beq not_apply
 str r0,[r4,#36]
 pop {r4,r5,r6,pc}
not_apply:
 movs r0,#64
 tst r5,r0
 beq not_up
 ldr r0,[r4,#4]
 subs r0,#1
 bpl store_row
 movs r0,#6
 b store_row
not_up:
 movs r0,#128
 tst r5,r0
 beq not_down
 ldr r0,[r4,#4]
 adds r0,#1
 cmp r0,#7
 blo store_row
 movs r0,#0
store_row:
 str r0,[r4,#4]
 b changed
not_down:
 movs r1,#1
 movs r0,#16
 tst r5,r0
 bne alter_value
 movs r0,#32
 tst r5,r0
 beq shoulder
 negs r1,r1
 b alter_value
shoulder:
 movs r0,#1
 lsls r0,r0,#8
 tst r5,r0
 beq left_shoulder
 movs r1,#10
 b alter_value
left_shoulder:
 lsls r0,r0,#1
 tst r5,r0
 beq idle
 movs r1,#10
 negs r1,r1
alter_value:
 movs r0,r4
 bl change_value
changed:
 movs r0,#1
 str r0,[r4,#40]
idle:
 movs r0,#0
 pop {r4,r5,r6,pc}
.ltorg

change_value:
 push {r4,r5,r6,r7,lr}
 movs r4,r0
 ldr r5,[r4,#4]
 movs r6,r1
 movs r7,#0
 cmp r5,#0
 bne change_map
 ldr r0,=config
 ldr r7,[r0,#4]
 subs r7,#1
 b field_range
change_map:
 cmp r5,#1
 bne change_state
 ldr r0,=config
 ldr r7,[r0,#12]
 subs r7,#1
 b field_range
change_state:
 cmp r5,#2
 bne change_xy
 ldr r0,=config
 ldr r0,[r0,#8]
 ldr r1,[r4,#12]
 lsls r1,r1,#4
 adds r0,r0,r1
 ldrh r7,[r0,#6]
 b field_range
change_xy:
 cmp r5,#4
 bhi change_direction
 movs r0,#8
 muls r6,r0
 ldr r7,=32767
 b field_range
change_direction:
 movs r7,#3
 cmp r5,#5
 beq field_range
 movs r7,#2
field_range:
 // Rows 0..5 live at offsets 8..28 except direction at 32 / action at 28.
 movs r0,r5
 lsls r0,r0,#2
 adds r0,#8
 cmp r5,#5
 bne not_direction_field
 movs r0,#32
not_direction_field:
 cmp r5,#6
 bne use_field
 movs r0,#28
use_field:
 adds r3,r4,r0
 ldr r0,[r3]
 adds r0,r0,r6
 movs r2,#0
 cmp r5,#3
 beq signed_field
 cmp r5,#4
 bne clamp_field
signed_field:
 ldr r2,=-32768
clamp_field:
 cmp r0,r2
 bge above_minimum
 movs r0,r7
above_minimum:
 cmp r0,r7
 ble below_maximum
 movs r0,r2
below_maximum:
 str r0,[r3]
 cmp r5,#1
 bne maybe_state
 movs r0,#0
 str r0,[r4,#16]
 b load_spawn
maybe_state:
 cmp r5,#2
 bne changed_value_done
load_spawn:
 ldr r0,=config
 ldr r0,[r0,#8]
 ldr r1,[r4,#12]
 lsls r1,r1,#4
 adds r0,r0,r1
 ldr r0,[r0,#8]
 ldr r1,[r4,#16]
 cmp r1,#0
 beq state_index
 subs r1,#1
state_index:
 lsls r1,r1,#2
 adds r0,r0,r1
 movs r1,#0
 ldrsh r2,[r0,r1]
 str r2,[r4,#20]
 movs r1,#2
 ldrsh r2,[r0,r1]
 str r2,[r4,#24]
changed_value_done:
 pop {r4,r5,r6,r7,pc}
.ltorg

// A small native task owns its VM sequence and code in one allocation.
queue_action:
 push {r4,r5,r6,r7,lr}
 sub sp,#4
 movs r4,r0
 ldr r0,=0x086b8034
 ldr r0,[r0,#16]
 ldr r1,=0x610
 adds r7,r0,r1
 ldr r0,[r7]
 cmp r0,#32
 blo queue_has_space
 movs r0,#0
 b queue_return
queue_has_space:
 movs r0,#240
 CALL 0x0803d5b9
 movs r5,r0
 cmp r0,#0
 beq queue_return
 ldr r1,=0x08049264
 str r1,[r5]
 movs r1,#1
 str r1,[r5,#4]
 adds r0,r5,#0
 adds r0,#16
 str r0,[r5,#8]
 movs r0,#0
 str r0,[r5,#12]
 str r0,[r5,#20]
 adds r0,r5,#0
 adds r0,#24
 str r0,[r5,#16]
 movs r0,#1
 strh r0,[r5,#24]
 movs r0,#0
 strb r0,[r5,#26]
 adds r6,r5,#0
 adds r6,#27
 ldr r0,[r4,#28]
 cmp r0,#1
 beq maybe_travel
 ldr r0,[r4,#8]
 cmp r0,#0
 beq maybe_travel
 lsls r0,r0,#3
 ldr r1,=config
 ldr r1,[r1]
 adds r0,r0,r1
 ldrh r1,[r0,#4]
 str r1,[sp]
 movs r0,r6
 bl emit_value
 movs r6,r0
 ldr r0,[r4,#8]
 lsls r0,r0,#3
 ldr r1,=config
 ldr r1,[r1]
 adds r0,r0,r1
 ldrh r1,[r0,#6]
 movs r0,r6
 bl emit_value
 movs r1,#0x9d
 bl emit_call
 movs r6,r0
 ldr r1,[sp]
 bl emit_value
 movs r1,#0x95
 bl emit_call
 movs r6,r0
maybe_travel:
 ldr r0,[r4,#28]
 cmp r0,#0
 beq set_facing
 ldr r0,[r4,#12]
 lsls r0,r0,#4
 ldr r1,=config
 ldr r1,[r1,#8]
 adds r0,r0,r1
 ldrb r1,[r0,#4]
 movs r0,r6
 bl emit_value
 movs r6,r0
 ldr r0,[r4,#12]
 lsls r0,r0,#4
 ldr r1,=config
 ldr r1,[r1,#8]
 adds r0,r0,r1
 ldrb r1,[r0,#5]
 movs r0,r6
 bl emit_value
 ldr r1,[r4,#16]
 bl emit_value
 ldr r1,[r4,#20]
 bl emit_value
 ldr r1,[r4,#24]
 bl emit_value
 movs r1,#0x77
 bl emit_call
 movs r1,#12
 bl emit_value
 movs r1,#0x79
 bl emit_call
 movs r6,r0
set_facing:
 movs r0,r6
 movs r1,#0
 bl emit_value
 ldr r1,[r4,#32]
 bl emit_value
 movs r1,#0x53
 bl emit_call
 movs r1,#17
 strb r1,[r0]
 ldr r0,[r7]
 adds r1,r0,#1
 str r1,[r7]
 lsls r0,r0,#2
 adds r0,r0,r7
 str r5,[r0,#4]
 movs r0,#1
queue_return:
 add sp,#4
 pop {r4,r5,r6,r7,pc}
.ltorg
emit_call:
 movs r2,#2
 strb r2,[r0]
 strb r1,[r0,#1]
 adds r0,#2
 bx lr
emit_value:
 movs r2,#1
 strb r2,[r0]
 cmp r1,#0
 bge positive_value
 negs r1,r1
 lsls r1,r1,#1
 adds r1,#1
 b encoded_value
positive_value:
 lsls r1,r1,#1
encoded_value:
 lsrs r2,r1,#14
 movs r3,#128
 orrs r2,r3
 strb r2,[r0,#1]
 lsrs r2,r1,#7
 orrs r2,r3
 strb r2,[r0,#2]
 movs r2,#127
 ands r2,r1
 strb r2,[r0,#3]
 adds r0,#4
 bx lr
.balign 4
directions:
.word face_down,face_up,face_left,face_right
actions:
.word action_character,action_travel,action_both
// Text literals are emitted as UTF-16 by the build script below.
TEXT_LITERALS
.balign 4
blob_end:
