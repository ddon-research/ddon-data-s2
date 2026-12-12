struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v0_;
    r0_ = ((_e5.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e24 = c[6];
    let _e26 = r0_;
    r1_.x = vec4(dot(_e24, _e26)).x;
    let _e33 = r1_;
    let _e37 = c[2];
    r1_ = (_e33.xxxx * _e37);
    let _e42 = c[5];
    let _e44 = r0_;
    r2_.x = vec4(dot(_e42, _e44)).x;
    let _e52 = c[7];
    let _e54 = r0_;
    r0_.x = vec4(dot(_e52, _e54)).x;
    let _e61 = r2_;
    let _e65 = c[1];
    let _e67 = r1_;
    r1_ = ((_e61.xxxx * _e65) + _e67);
    let _e72 = r0_;
    let _e76 = c[3];
    let _e78 = r1_;
    r0_ = ((_e72.xxxx * _e76) + _e78);
    let _e83 = r0_;
    let _e86 = c[4];
    r0_ = (_e83 + _e86);
    let _e91 = c[9];
    let _e94 = r0_;
    let _e98 = r0_;
    o0_.x = ((_e91.xxxx * -(_e94.wwww)) + _e98.xxxx).x;
    let _e107 = c[9];
    let _e110 = r0_;
    let _e113 = r0_;
    o0_.y = ((_e107.yyyy * _e110.wwww) + _e113.yyyy).y;
    let _e121 = r0_;
    let _e125 = c[8];
    o0_.z = (_e121.zzzz + _e125.zzzz).z;
    let _e132 = r0_;
    o0_.w = _e132.wwww.w;
    let _e138 = r0_;
    let _e139 = _e138.zwzw;
    o1_.x = _e139.x;
    o1_.y = _e139.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    let _e153 = v1_;
    o3_ = _e153.xyxy;
    let _e157 = o0_;
    let _e159 = o1_;
    let _e161 = o2_;
    let _e163 = o3_;
    return Output(_e157, _e159, _e161, _e163);
}
