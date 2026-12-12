struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
}

@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main() -> Output {
    let _e2 = c[6];
    r0_.w = _e2.wwww.w;
    let _e8 = r0_;
    let _e12 = c[2];
    r0_ = (_e8.wwww * _e12);
    let _e17 = c[5];
    r1_.w = _e17.wwww.w;
    let _e23 = r1_;
    let _e27 = c[1];
    let _e29 = r0_;
    r0_ = ((_e23.wwww * _e27) + _e29);
    let _e35 = c[7];
    r1_.w = _e35.wwww.w;
    let _e41 = r1_;
    let _e45 = c[3];
    let _e47 = r0_;
    r0_ = ((_e41.wwww * _e45) + _e47);
    let _e52 = r0_;
    let _e55 = c[4];
    r0_ = (_e52 + _e55);
    let _e60 = c[9];
    let _e63 = r0_;
    let _e67 = r0_;
    o0_.x = ((_e60.xxxx * -(_e63.wwww)) + _e67.xxxx).x;
    let _e76 = c[9];
    let _e79 = r0_;
    let _e82 = r0_;
    o0_.y = ((_e76.yyyy * _e79.wwww) + _e82.yyyy).y;
    let _e90 = r0_;
    let _e94 = c[8];
    o0_.z = (_e90.zzzz + _e94.zzzz).z;
    let _e101 = r0_;
    o0_.w = _e101.wwww.w;
    let _e107 = r0_;
    let _e108 = _e107.zwzw;
    o1_.x = _e108.x;
    o1_.y = _e108.y;
    let _e115 = o0_;
    let _e117 = o1_;
    return Output(_e115, _e117);
}
