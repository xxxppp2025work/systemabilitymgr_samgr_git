enum Shift {
    Critical = 0,
    High,
    Normal,
    Default,
    Proto,
}

const DUMP_FLAG_PRIORITY_CRITICAL: u32 = 1 << Shift::Critical as usize;
const DUMP_FLAG_PRIORITY_HIGH: u32 = 1 << Shift::High as usize;
const DUMP_FLAG_PRIORITY_NORMAL: u32 = 1 << Shift::Normal as usize;

const DUMP_FLAG_PRIORITY_DEFAULT: u32 = 1 << Shift::Default as usize;
const DUMP_FLAG_PRIORITY_ALL: u32 = DUMP_FLAG_PRIORITY_CRITICAL
    | DUMP_FLAG_PRIORITY_HIGH
    | DUMP_FLAG_PRIORITY_NORMAL
    | DUMP_FLAG_PRIORITY_DEFAULT;
const DUMP_FLAG_PROTO: u32 = 1 << Shift::Proto as usize;

#[repr(u32)]
pub enum DumpFlagPriority {
    Critical = DUMP_FLAG_PRIORITY_CRITICAL,
    High = DUMP_FLAG_PRIORITY_HIGH,
    Normal = DUMP_FLAG_PRIORITY_NORMAL,
    Default = DUMP_FLAG_PRIORITY_DEFAULT,
    All = DUMP_FLAG_PRIORITY_ALL,
    Proto = DUMP_FLAG_PROTO,
}
