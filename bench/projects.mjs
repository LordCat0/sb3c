import { B, ProjectBuilder } from './lib/builder.mjs';

// wraps a kernel so every project times itself the same way
const timed = (project, setup, kernel, warp = true) => {
  project.define('run', [], warp, kernel);
  project.whenFlag([
    B.set('done', 0),
    ...setup,
    B.set('t0', B.days()),
    B.call('run'),
    B.set('elapsed', B.mul(B.sub(B.days(), B.v('t0')), 86400)),
    B.say(B.join('result ', B.v('result'))),
    B.say(B.join('elapsed ', B.v('elapsed'))),
    B.set('done', 1)
  ]);
  return project.build();
};

const loopKernel = (n) => [
  B.set('sum', 0),
  B.set('i', 0),
  B.repeat(n, [
    B.change('i', 1),
    B.change('sum', B.mul(B.mod(B.v('i'), 7), B.v('i')))
  ]),
  B.set('result', B.v('sum'))
];

export const BENCHMARKS = [
  {
    name: 'loop',
    title: 'Arithmetic loop',
    detail: 'adds up (i mod 7) * i in a tight loop',
    size: 20000000,
    build: (n) => timed(new ProjectBuilder(), [], loopKernel(n))
  },
  {
    name: 'sieve',
    title: 'Prime sieve',
    detail: 'sieve of Eratosthenes over a 200,000 item list, many rounds',
    size: 40,
    build: (n) => {
      // scratch caps lists at 200,000 items, so the list stays that size and the rounds scale
      const limit = 200000;
      return timed(
        new ProjectBuilder(),
        [],
        [
          B.set('count', 0),
          B.repeat(n, [
            B.deleteAll('flags'),
            B.repeat(limit, [B.push('flags', 1)]),
            B.set('i', 2),
            B.until(B.gt(B.mul(B.v('i'), B.v('i')), limit), [
              B.when(B.eq(B.item('flags', B.v('i')), 1), [
                B.set('j', B.mul(B.v('i'), B.v('i'))),
                B.until(B.gt(B.v('j'), limit), [
                  B.replace('flags', B.v('j'), 0),
                  B.change('j', B.v('i'))
                ])
              ]),
              B.change('i', 1)
            ]),
            B.set('i', 2),
            B.repeat(limit - 1, [
              B.when(B.eq(B.item('flags', B.v('i')), 1), [
                B.change('count', 1)
              ]),
              B.change('i', 1)
            ])
          ]),
          B.set('result', B.v('count'))
        ]
      );
    }
  },
  {
    name: 'fib',
    title: 'Recursive fibonacci',
    detail: 'custom block recursion with a list as the stack',
    size: 27,
    scale: (n, factor) => n - Math.round(Math.log(factor) / Math.log(1.618)),
    build: (n) => {
      const project = new ProjectBuilder();
      project.define('fib %s', ['n'], true, [
        B.either(
          B.lt(B.arg('n'), 2),
          [B.set('r', B.arg('n'))],
          [
            B.call('fib %s', [B.sub(B.arg('n'), 1)]),
            B.push('stack', B.v('r')),
            B.call('fib %s', [B.sub(B.arg('n'), 2)]),
            B.set('r', B.add(B.v('r'), B.item('stack', B.lengthOf('stack')))),
            B.deleteOf('stack', B.lengthOf('stack'))
          ]
        )
      ]);
      return timed(
        project,
        [B.deleteAll('stack')],
        [B.call('fib %s', [n]), B.set('result', B.v('r'))]
      );
    }
  },
  {
    name: 'mandelbrot',
    title: 'Mandelbrot set',
    detail: 'floating point escape loops, no drawing',
    size: 400,
    scale: (n, factor) => Math.round(n / Math.sqrt(factor)),
    build: (n) =>
      timed(
        new ProjectBuilder(),
        [],
        [
          B.set('total', 0),
          B.set('py', 0),
          B.repeat(n, [
            B.set('px', 0),
            B.repeat(n, [
              B.set('x0', B.sub(B.mul(B.div(B.v('px'), n), 3.5), 2.5)),
              B.set('y0', B.sub(B.mul(B.div(B.v('py'), n), 2), 1)),
              B.set('x', 0),
              B.set('y', 0),
              B.set('iter', 0),
              B.until(
                B.or(
                  B.gt(
                    B.add(B.mul(B.v('x'), B.v('x')), B.mul(B.v('y'), B.v('y'))),
                    4
                  ),
                  B.gt(B.v('iter'), 199)
                ),
                [
                  B.set(
                    'xt',
                    B.add(
                      B.sub(
                        B.mul(B.v('x'), B.v('x')),
                        B.mul(B.v('y'), B.v('y'))
                      ),
                      B.v('x0')
                    )
                  ),
                  B.set(
                    'y',
                    B.add(B.mul(B.mul(2, B.v('x')), B.v('y')), B.v('y0'))
                  ),
                  B.set('x', B.v('xt')),
                  B.change('iter', 1)
                ]
              ),
              B.change('total', B.v('iter')),
              B.change('px', 1)
            ]),
            B.change('py', 1)
          ]),
          B.set('result', B.v('total'))
        ]
      )
  },
  {
    name: 'sort',
    title: 'Insertion sort',
    detail: 'sorts a list of pseudo random numbers',
    size: 6000,
    scale: (n, factor) => Math.round(n / Math.sqrt(factor)),
    build: (n) =>
      timed(
        new ProjectBuilder(),
        [
          B.deleteAll('data'),
          B.set('seed', 1),
          B.repeat(n, [
            B.set('seed', B.mod(B.add(B.mul(B.v('seed'), 75), 74), 65537)),
            B.push('data', B.v('seed'))
          ])
        ],
        [
          B.set('i', 2),
          B.repeat(n - 1, [
            B.set('key', B.item('data', B.v('i'))),
            B.set('j', B.sub(B.v('i'), 1)),
            B.until(
              B.or(
                B.lt(B.v('j'), 1),
                B.not(B.gt(B.item('data', B.v('j')), B.v('key')))
              ),
              [
                B.replace('data', B.add(B.v('j'), 1), B.item('data', B.v('j'))),
                B.change('j', -1)
              ]
            ),
            B.replace('data', B.add(B.v('j'), 1), B.v('key')),
            B.change('i', 1)
          ]),
          B.set(
            'result',
            B.add(B.item('data', 1), B.item('data', Math.floor(n / 2)))
          )
        ]
      )
  },
  {
    name: 'collatz',
    title: 'Collatz chains',
    detail: 'longest chain search with mod, divide and branches',
    size: 300000,
    build: (n) =>
      timed(
        new ProjectBuilder(),
        [],
        [
          B.set('best', 0),
          B.set('i', 1),
          B.repeat(n, [
            B.set('x', B.v('i')),
            B.set('steps', 0),
            B.until(B.eq(B.v('x'), 1), [
              B.either(
                B.eq(B.mod(B.v('x'), 2), 0),
                [B.set('x', B.div(B.v('x'), 2))],
                [B.set('x', B.add(B.mul(B.v('x'), 3), 1))]
              ),
              B.change('steps', 1)
            ]),
            B.when(B.gt(B.v('steps'), B.v('best')), [
              B.set('best', B.v('steps'))
            ]),
            B.change('i', 1)
          ]),
          B.set('result', B.v('best'))
        ]
      )
  },
  {
    name: 'strings',
    title: 'String building',
    detail: 'join, letter of and length of on growing text',
    size: 1000000,
    build: (n) =>
      timed(
        new ProjectBuilder(),
        [],
        [
          B.set('s', ''),
          B.set('count', 0),
          B.set('i', 0),
          B.repeat(n, [
            B.change('i', 1),
            B.set(
              's',
              B.join(
                B.v('s'),
                B.letter(B.add(B.mod(B.v('i'), 10), 1), 'abcdefghij')
              )
            ),
            B.when(B.eq(B.letter(B.length(B.v('s')), B.v('s')), 'e'), [
              B.change('count', 1)
            ]),
            B.when(B.gt(B.length(B.v('s')), 60), [
              B.change('count', B.length(B.v('s'))),
              B.set('s', '')
            ])
          ]),
          B.set('result', B.v('count'))
        ]
      )
  },
  {
    name: 'nbody',
    title: 'Particle physics',
    detail: 'gravity between 8 bodies stored in lists, uses sqrt',
    size: 40000,
    build: (n) => {
      const bodies = 8;
      const setup = [
        B.deleteAll('bx'),
        B.deleteAll('by'),
        B.deleteAll('vx'),
        B.deleteAll('vy'),
        B.set('k', 0)
      ];
      setup.push(
        B.repeat(bodies, [
          B.change('k', 1),
          B.push(
            'bx',
            B.mul(
              B.math('cos', B.mul(B.v('k'), 45)),
              B.add(50, B.mul(B.v('k'), 7))
            )
          ),
          B.push(
            'by',
            B.mul(
              B.math('sin', B.mul(B.v('k'), 45)),
              B.add(50, B.mul(B.v('k'), 7))
            )
          ),
          B.push('vx', 0),
          B.push('vy', 0)
        ])
      );
      return timed(new ProjectBuilder(), setup, [
        B.repeat(n, [
          B.set('a', 1),
          B.repeat(bodies, [
            B.set('b', 1),
            B.repeat(bodies, [
              B.when(B.not(B.eq(B.v('a'), B.v('b'))), [
                B.set(
                  'dx',
                  B.sub(B.item('bx', B.v('b')), B.item('bx', B.v('a')))
                ),
                B.set(
                  'dy',
                  B.sub(B.item('by', B.v('b')), B.item('by', B.v('a')))
                ),
                B.set(
                  'd',
                  B.add(
                    B.math(
                      'sqrt',
                      B.add(
                        B.mul(B.v('dx'), B.v('dx')),
                        B.mul(B.v('dy'), B.v('dy'))
                      )
                    ),
                    1
                  )
                ),
                B.set('f', B.div(0.01, B.mul(B.v('d'), B.v('d')))),
                B.replace(
                  'vx',
                  B.v('a'),
                  B.add(B.item('vx', B.v('a')), B.mul(B.v('f'), B.v('dx')))
                ),
                B.replace(
                  'vy',
                  B.v('a'),
                  B.add(B.item('vy', B.v('a')), B.mul(B.v('f'), B.v('dy')))
                )
              ]),
              B.change('b', 1)
            ]),
            B.change('a', 1)
          ]),
          B.set('a', 1),
          B.repeat(bodies, [
            B.replace(
              'bx',
              B.v('a'),
              B.add(B.item('bx', B.v('a')), B.item('vx', B.v('a')))
            ),
            B.replace(
              'by',
              B.v('a'),
              B.add(B.item('by', B.v('a')), B.item('vy', B.v('a')))
            ),
            B.change('a', 1)
          ])
        ]),
        B.set(
          'result',
          B.round(B.mul(B.add(B.item('bx', 1), B.item('by', 5)), 1000000))
        )
      ]);
    }
  },
  {
    name: 'yield-loop',
    title: 'Loop with screen refresh',
    detail: 'the arithmetic loop without "run without screen refresh"',
    size: 3000000,
    build: (n) => timed(new ProjectBuilder(), [], loopKernel(n), false)
  },
  {
    name: 'threads',
    title: '200 scripts at once',
    detail: 'clones counting together, every lap is a script switch',
    size: 5000,
    build: (n) => {
      const clones = 200;
      const project = new ProjectBuilder();
      project.whenCloned([
        B.repeat(n, [B.change('counter', 1)]),
        B.change('finished', 1)
      ]);
      return timed(
        project,
        [B.set('counter', 0), B.set('finished', 0)],
        [
          B.repeat(clones, [B.cloneSelf()]),
          B.until(B.eq(B.v('finished'), clones), []),
          B.set('result', B.v('counter'))
        ],
        false
      );
    }
  }
];

// shrinks a benchmark for the slow engines, most scale straight down
export const sizeFor = (benchmark, factor) => {
  if (factor === 1) {
    return benchmark.size;
  }
  if (benchmark.scale) {
    return benchmark.scale(benchmark.size, factor);
  }
  return Math.max(1, Math.round(benchmark.size / factor));
};
