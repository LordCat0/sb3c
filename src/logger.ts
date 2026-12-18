import { chalkStderr as chalk } from 'chalk';

export class Logger {
  static error(message: string): void {
    console.error(`${chalk.red.bold('sb3c:')} ${message}`);
  }

  static warning(message: string): void {
    console.error(`${chalk.yellow.bold('warning:')} ${message}`);
  }

  static command(command: string): void {
    console.error(chalk.dim(command));
  }
}
