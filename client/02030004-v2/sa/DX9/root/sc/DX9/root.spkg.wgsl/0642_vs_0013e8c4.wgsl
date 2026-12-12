struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e6 = v0_;
    let _e8 = (_e4 * _e6.wwww);
    r0_.x = _e8.x;
    r0_.y = _e8.y;
    let _e15 = v0_;
    let _e19 = c[1];
    let _e21 = r0_;
    let _e23 = ((_e15.zzzz * _e19) + _e21);
    r0_.x = _e23.x;
    r0_.y = _e23.y;
    let _e30 = r0_;
    let _e34 = c[4];
    let _e36 = (_e30.xyxy + _e34.xyxy);
    o1_.z = _e36.z;
    o1_.w = _e36.w;
    let _e44 = c[5];
    let _e46 = v0_;
    let _e47 = (_e44 + _e46);
    r0_.x = _e47.x;
    r0_.y = _e47.y;
    let _e54 = r0_;
    let _e57 = c[5];
    let _e59 = (_e54 * _e57.zwzw);
    r0_.x = _e59.x;
    r0_.y = _e59.y;
    let _e66 = r0_;
    let _e69 = c[7];
    let _e70 = max(_e66, _e69);
    r0_.x = _e70.x;
    r0_.y = _e70.y;
    let _e77 = r0_;
    let _e80 = c[7];
    let _e82 = min(_e77, _e80.zwzw);
    o1_.x = _e82.x;
    o1_.y = _e82.y;
    let _e90 = c[6];
    let _e94 = v0_;
    o0_.x = (-(_e90.xxxx) + _e94.xxxx).x;
    let _e102 = c[6];
    let _e105 = v0_;
    o0_.y = (_e102.yyyy + _e105.yyyy).y;
    let _e116 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e116.z;
    o0_.w = _e116.w;
    let _e123 = o0_;
    let _e125 = o1_;
    return Output(_e123, _e125);
}
