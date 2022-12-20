// fn print_hello_world() {
//     println!("rust dlopen!!!!!!!!");
// }
const fn return_one() -> i32 {
    let temp = 1;
    return  temp;
}
const  TEMP:i32 = return_one();
pub extern "C" fn get() -> i32 {
     return  TEMP;
}