struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@builtin(position) position: vec4<f32>) -> Output {
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e15 = vPos;
    let _e16 = (vec4<f32>(0.5f, 2f, 0f, 1f).xxxx + _e15);
    r0_.x = _e16.x;
    r0_.y = _e16.y;
    let _e23 = r0_;
    let _e25 = fract(_e23.xyxy);
    r0_.z = _e25.z;
    r0_.w = _e25.w;
    let _e32 = r0_;
    let _e36 = r0_;
    let _e37 = (-(_e32.zwzw) + _e36);
    r0_.x = _e37.x;
    r0_.y = _e37.y;
    let _e44 = r0_;
    let _e52 = (_e44.xyxy * vec4<f32>(0.5f, 2f, 0f, 1f).xxxx);
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e59 = r0_;
    let _e61 = fract(abs(_e59));
    r0_.z = _e61.z;
    r0_.w = _e61.w;
    let _e68 = r0_;
    let _e70 = r0_;
    let _e73 = r0_;
    let _e79 = select(-(_e73.zwzw), _e70.zwzw, (_e68 >= vec4(0f)));
    r0_.x = _e79.x;
    r0_.y = _e79.y;
    r1_.y = vec4<f32>(0.5f, 2f, 0f, 1f).yyyy.y;
    let _e95 = r0_;
    let _e97 = r1_;
    let _e101 = c[1];
    let _e104 = ((_e95 * _e97.yyyy) + -(_e101));
    r0_.x = _e104.x;
    r0_.y = _e104.y;
    let _e111 = r0_;
    let _e129 = select(vec4<f32>(0.5f, 2f, 0f, 1f).wwww, vec4<f32>(0.5f, 2f, 0f, 1f).zzzz, (-(abs(_e111)) >= vec4(0f)));
    r0_.x = _e129.x;
    r0_.y = _e129.y;
    let _e136 = r0_;
    let _e139 = r0_;
    r0_.x = (_e136.yyyy + _e139.xxxx).x;
    let _e146 = r0_;
    r0_ = select(-(vec4<f32>(0.5f, 2f, 0f, 1f).wwww), -(vec4<f32>(0.5f, 2f, 0f, 1f).zzzz), (-(_e146.xxxx) >= vec4(0f)));
    let _e169 = r0_;
    if ((((_e169.x < 0f) || (_e169.y < 0f)) || (_e169.z < 0f)) || (_e169.w < 0f)) {
        discard;
    }
    oC0_ = vec4<f32>(0.5f, 2f, 0f, 1f).zzzz;
    let _e190 = oC0_;
    return Output(_e190);
}
