use samgr_rust::Cfunc;

fn main() {
    unsafe{ //unsafe 作用域,将引入的C函数,代码约束,保证安全性
        Cfunc();
    }
    print!("unsafe_ask");
}