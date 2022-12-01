use std::os::raw::c_int;

//#[link(name = "c_func")]
extern "C"{
    pub fn Cfunc() -> (); 
}

