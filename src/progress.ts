import { chalkStderr as chalk } from 'chalk';
import ora from 'ora';

// roughly matching how long each stage takes
const STAGES = {
  load: 0,
  analyze: 5,
  assets: 10,
  generate: 30,
  runtime: 35,
  compile: 70,
  done: 100
} as const;

export type Stage = Exclude<keyof typeof STAGES, 'done'>;

const BAR_WIDTH = 24;
const REPAINT_INTERVAL = 80;

export class Progress {
  private readonly spinner = ora({
    stream: process.stderr,
    color: 'cyan',
    discardStdin: false,
    suffixText: () => chalk.dim(`${this.elapsed()}s`)
  });
  private readonly startedAt = Date.now();
  private stage: Stage = 'load';
  private lastPaint = 0;

  private elapsed(): string {
    return ((Date.now() - this.startedAt) / 1000).toFixed(1);
  }

  private static bar(percent: number): string {
    const filled = Math.round((percent / 100) * BAR_WIDTH);
    return (
      chalk.cyan('█'.repeat(filled)) +
      chalk.dim('░'.repeat(BAR_WIDTH - filled))
    );
  }

  private setText(percent: number, label: string): void {
    const number = `${Math.floor(percent)}%`.padStart(4);
    this.spinner.text = `${Progress.bar(percent)}${chalk.bold(number)} ${label}`;
  }

  begin(stage: Stage, label: string): void {
    if (!this.spinner.isEnabled) {
      return;
    }
    this.stage = stage;
    this.setText(STAGES[stage], label);
    this.spinner.start();
    this.paint();
  }

  advance(done: number, total: number, label: string): void {
    if (!this.spinner.isEnabled) {
      return;
    }
    const start = STAGES[this.stage];
    const next = Math.min(
      ...Object.values(STAGES).filter((percent) => percent > start)
    );
    this.setText(start + (next - start) * (done / total), label);
    if (Date.now() - this.lastPaint >= REPAINT_INTERVAL) {
      this.paint();
    }
  }

  private paint(): void {
    this.spinner.render();
    this.lastPaint = Date.now();
  }

  stop(): void {
    if (this.spinner.isSpinning) {
      this.spinner.stop();
    }
  }

  finish(output: string): void {
    if (!this.spinner.isEnabled) {
      return;
    }
    this.stop();
    console.error(
      `${chalk.green('✔')} built ${chalk.bold(output)} in ${this.elapsed()}s`
    );
  }
}
