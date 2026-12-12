struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    r0_.x = vec4<f32>(0f, 1f, -1f, 0f).xxxx.x;
    let _e13 = c[2];
    let _e17 = r0_;
    if (-(_e13.zzzz).x < _e17.xxxx.x) {
        r0_.x = vec4<f32>(0f, 1f, -1f, 0f).xxxx.x;
    } else {
        let _e32 = v0_;
        r0_.y = vec4((1f / _e32.wwww.w)).y;
        let _e42 = r0_;
        let _e45 = v0_;
        let _e46 = (_e42.yyyy * _e45);
        r1_.x = _e46.x;
        r1_.y = _e46.y;
        r1_.z = _e46.z;
        let _e55 = r1_;
        let _e72 = select(vec4<f32>(0f, 1f, -1f, 0f).yyyy, vec4<f32>(0f, 1f, -1f, 0f).xxxx, (-(_e55) >= vec4(0f)));
        r1_.x = _e72.x;
        r1_.y = _e72.y;
        r1_.z = _e72.z;
        let _e81 = r1_;
        let _e84 = r1_;
        r0_.z = (_e81.yyyy * _e84.xxxx).z;
        let _e91 = r1_;
        let _e94 = r0_;
        r0_.z = (_e91.zzzz * _e94.zzzz).z;
        let _e101 = v0_;
        let _e103 = r0_;
        let _e112 = ((_e101 * _e103.yyyy) + vec4<f32>(0f, 1f, -1f, 0f).zzzz);
        r1_.x = _e112.x;
        r1_.y = _e112.y;
        r1_.z = _e112.z;
        let _e121 = r1_;
        let _e137 = select(vec4<f32>(0f, 1f, -1f, 0f).yyyy, vec4<f32>(0f, 1f, -1f, 0f).xxxx, (_e121 >= vec4(0f)));
        r1_.x = _e137.x;
        r1_.y = _e137.y;
        r1_.z = _e137.z;
        let _e146 = r1_;
        let _e149 = r1_;
        r0_.w = (_e146.yyyy * _e149.xxxx).w;
        let _e156 = r1_;
        let _e159 = r0_;
        r0_.w = (_e156.zzzz * _e159.wwww).w;
        let _e166 = r0_;
        let _e169 = r0_;
        r0_.z = (_e166.wwww * _e169.zzzz).z;
        let _e176 = r0_;
        let _e179 = r0_;
        if (_e176.zzzz.x != -(_e179.zzzz).x) {
            let _e186 = v0_;
            let _e189 = r0_;
            r0_.y = ((_e186.zzzz * -(_e189.yyyy)) + vec4<f32>(0f, 1f, -1f, 0f).yyyy).y;
            let _e204 = r0_;
            r0_.x = select(vec4<f32>(0f, 1f, -1f, 0f).yyyy, vec4<f32>(0f, 1f, -1f, 0f).xxxx, (_e204.yyyy >= vec4(0f))).x;
        } else {
            r0_.x = vec4<f32>(0f, 1f, -1f, 0f).xxxx.x;
        }
    }
    let _e235 = r0_;
    oC0_ = _e235.xxxx;
    let _e239 = oC0_;
    return Output(_e239);
}
